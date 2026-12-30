# Failures in the lowering/frontend found while testing `ccdriver`

The compiler follows `ftlc-rux.sh` -> `rux/ccast`/`rux/ccsema` (`lower`) ->
`rux/ccemit`. These are current failures that belong to the untouched
neighboring modules (`rux/ccast`, `rux/ccsema`, `rux/irlib`) or to their
frontend parsers; the test suite in `rux/ccdriver/tests/` keeps all its 63
programs passing by avoiding these shapes. The struct-by-value, repeated
function-id, large-literal and nested-designator faults listed in earlier
revisions now pass and are covered by the corpus and driver tests.

## `rux/ccsema`: 64-bit switch case values are truncated to 32 bits

`Switch` case constants are narrowed to 32 bits before being written to the
IR, so distinct 64-bit cases collide or select the wrong target:

```c
int sw(long x) {
  switch (x) {
    case 9223372036854775807L: return 5;
    case -1L: return 6;
    case -9223372036854775807L: return 7;
    default: return 9;
  }
}
int main(void) { return sw(9223372036854775807L); }
```

`lower-ref` emits the cases as `9223372036854775807`, `18446744073709551615`
and `9223372036854775809`; Rux `lower` emits `4294967295` for all three (and
`4294967295` also collides with `case 4294967295L`). The program returns 9
instead of 5, and `ccemit` handles the correct 64-bit IR when given it.

## `rux/ccast`/`rux/ccsema`: more than 16 function parameters are rejected

Both `lower` and `rux/ccdriver/meta.rux` exit 3 for a function with 17 or more
parameters, while 16 parameters work:

```c
int f(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
      int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15,
      int a16) { return a0 + a16; }
int main(void) { return f(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17); }
```

## `rux/ccsema`: variadic calls with a non-literal format pack arguments

Calls to a variadic function whose format is not a string literal are lowered
as a hidden packed byte array rather than C varargs:

```c
int printf(const char *fmt, ...);
int main(void) {
  char *f = "%d %d\n";
  printf(f, 1, 2);
  return 0;
}
```

`lower` emits stores of the values into an `Alloca` and then
`Call @printf %format, %array`; `pf.rux` only rewrites literal-format calls to
fixed-signature stubs, and `ccemit` sees a malformed two-argument `printf`, so
the program prints garbage rather than `1 2`.

## `rux/ccast` parser used by `meta.rux`: compound literal in static/global initializer

The lowering itself handles these initializers (creating an anonymous global),
but `rux/ccdriver/meta.rux`'s ccast-based initializer parser exits 3, so the
driver cannot emit the metadata for the anonymous global:

```c
int f(void) { static int *p = &(int){7}; return *p; }
int main(void) { return f(); }
```

```c
struct P { int x; int y; };
struct P *g = &(struct P){5, 6};
int main(void) { return g->x * 10 + g->y; }
```

Both compile with `lower` alone; only `meta.rux` fails (driver exit 3).
