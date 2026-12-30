# Failures in the lowering/frontend found while testing `ccdriver`

The compiler follows `ftlc-rux.sh` -> `rux/ccast`/`rux/ccsema` (`lower`) ->
`rux/ccemit`.  These are failures that cannot be fixed inside `ccdriver` or
`ccemit` because they belong to the untouched modules (`rux/ccast`,
`rux/ccsema`, `rux/irlib`).  The test suite in `rux/ccdriver/tests/` keeps all
its 54 programs passing by avoiding these shapes.

## `rux/ccsema`: struct return by value

Returning a struct by value uses the old value-return IR instead of FTLC's
hidden return-slot pointer:

```c
struct Point { int x; int y; };
struct Point make_point(int x, int y) {
  struct Point p; p.x = x; p.y = y; return p;
}
int main(void) {
  struct Point p = make_point(10, 20);
  return p.x + p.y;
}
```

FTLC (`lower-ref`) lowers `make_point` as
`func make_point(i64, i32, i32) -> void`, passes the destination pointer as its
first argument, and copies into it with `MemCopy`.  Rux `lower` instead emits
`func make_point(i32, i32) -> i32` with `Ret %local_alloca`, so the caller
receives a truncated pointer to the callee's dead stack frame and the program
segfaults (observed exit 139, expected 30).  `tests/23_struct_basic.c` passes
the result pointer explicitly instead.

## `rux/ccsema`: struct parameter by value

Passing a struct by value is lowered as a scalar parameter:

```c
struct S { int a; int b; };
int sum(struct S s) { return s.a + s.b; }
int main(void) { struct S s = {3, 4}; return sum(s); }
```

`lower` emits `func sum(i32) -> i32` and calls it with the struct address
truncated to `i32`, while FTLC lowers `sum(i64) -> i32`, stores the pointer
argument, and indexes through it.  Observed stdout `-366100344`, expected `7`.

## `rux/ccast`: repeated function-address references reassign function ids

`func_id_of` in `rux/ccast/expr.rux` scans *other* symbols for an existing
function id but never checks the current symbol's own id, so taking the address
of the same function twice gives it two different ids:

```c
int add(int a, int b) { return a + b; }
int (*fp)(int, int) = add;          /* emits id 16 in the data image */
int main(void) {
  int (*q)(int, int) = add;         /* emits id 17 here */
  return fp(1, 2) + q(3, 4);        /* expected 3 + 7 = 10 */
}
```

FTLC uses id 16 for both references (`lower-ref` stores 16 in both places);
Rux `lower` emits `Store.i64 %slot, 17` for the local while the global image
still holds 16, and a dispatcher keyed by one id cannot resolve the other.
`tests/34_pointer_func.c` avoids this by taking each function's address once;
its dispatch through `ccemit` works.

## `rux/ccast`: large integer literals are truncated or refused

Decimal literals longer than ten digits lose their leading digits in
`rux/ccast/tok.rux`:

```c
long x = 1234567890123L;                 /* lower: Store 4567890123 */
unsigned long u = 10000000000000000000ul; /* lower: Store -3709551616 */
```

The correct values from `lower-ref` are `1234567890123` and the full 64-bit
pattern `0x8ac7230489e80000` (`-8446744073709551616`).  Hexadecimal
`0xfffffffffffffffful` is accepted by FTLC (`Store -1`) but makes Rux `lower`
exit 3.  `tests/47_compound_assign_bits.c` builds the large value with runtime
operations instead, and `tests/54_float_unsigned.c` does the same for the
unsigned conversion check.

## `rux/ccast`: nested designated initializers drop earlier elements

A designator chain that updates a sub-array rebuilds the enclosing array from
empty slots, discarding earlier designators for sibling elements:

```c
struct P { int x; int y; };
struct B { struct P p[2]; int v[3]; };
struct B b = { .p[1].y = 7, .p[0] = {8, 9}, .v = {[1] = 4} };
int main(void) { return b.p[1].y; }
```

Both the global image from `meta.rux` and the local lowering omit `p[1].y`
(its bytes stay zero); FTLC returns `7`, Rux returns `0`.  The same bug appears
in the lowering of the local version of the initializer.  `tests/27_struct_designated.c`
and `tests/49_local_initializers.c` use designators only on disjoint aggregates
and pass.
