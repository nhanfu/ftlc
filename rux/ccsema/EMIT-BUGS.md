# Code generator faults found while testing larger C programs

These failures are in `rux/ccemit` (not in `rux/ccast`, `rux/ccsema` or
`rux/irlib`).  The lowering produces the expected IR, and FTLC's output is
different.

## Function pointer dispatch loses a function whose name is a prefix of an earlier one

`find_fn_by_hex` in `rux/ccemit/parts/abi.rux` matches a metadata function name
by comparing only its first `name_len` bytes with an IR function's name, without
checking that the IR function name has the same length.  A function pointer
call then drops the id of `add` when `add_pair` appears earlier in the IR: the
metadata entry is matched against `add_pair`, whose parameter count differs, so
the id is not emitted in the dispatcher and the call returns 0.

```c
static int add_pair(int a, int b, int c) { return a + b + c; }
static int add(int a, int b) { return a + b; }
int main(void) {
  int (*f)(int, int) = add;
  int x = add_pair(1, 2, 3);
  return f(1, 2) + x * 0;
}
```

Rux exits 0; FTLC exits 3.  Direct calls to `add` work; only the function
pointer call is wrong.  A fix checks the IR function's name length before
comparing the bytes.

## Driver metadata refuses a const variable as an array bound

`rux/ccdriver/meta.rux` exits 3 for an array whose bound is a `const int`
variable, even though the front end folds the bound and the lowering emits
the expected alloca (40 bytes).  FTLC accepts the program and returns 40.

```c
int main(void) { const int x = 10; int a[x]; return (int)sizeof(a); }
```

Rux's `lower` exits 0 with an `Alloca #40` and `Ret 40`; `meta` exits 3.

## main's argc is not initialized by the driver startup

A program whose `main` takes `argc` and `argv` sees garbage in `argc`:
the startup code calls `main` without passing the kernel's argument count
and vector in the System V registers.  FTLC returns 1 for

```c
int main(int argc, char **argv) { return argc; }
```

while Rux exits with a garbage status (224 in one run); `lower` emits the
same IR as `lower-ref`.

```c
#include <stdio.h>
int main(int argc, char **argv) { printf("%d\n", argc); return 0; }
```

FTLC prints 1; Rux prints an arbitrary large number.

## Function pointer in a static or global initializer (`meta.rux`)

The front end lowers these programs, and FTLC runs them, but
`rux/ccdriver/meta.rux` exits 3 while parsing the initializer: its local
declaration parser does not set the static-initializer context before calling
`ccast.decl::parse_initializer_typed`, so the compound literal becomes a local
temp instead of an anonymous global.

```c
int f(void) { static int *p = &(int){7}; return *p; }
int main(void) { return f(); }
```

FTLC exits 7; Rux `lower` emits IR, but `meta` and the driver exit 3.

## Function pointer callback across translation units

A function pointer converted to an FTLC function id in one object is not
resolved by the callee object's dispatcher, so a callback passed across files
runs the wrong function or returns 0.  `ccemit` only emits dispatch arms for the
functions defined in the same translation unit:

```c
/* a.c */
int apply(int (*f)(int, int), int a, int b) { return f(a, b); }

/* b.c */
int add(int a, int b) { return a + b; }
int apply(int (*)(int, int), int, int);
int main(void) { return apply(add, 2, 3); }
```

FTLC exits 5; Rux exits 0 (the dispatcher has no matching arm in `a.o`).

## Function pointer callback passed to libc

An integer function id (FTLC's representation of a function address) is passed
directly to a libc function expecting a machine address, so the call crashes:

```c
#include <stdlib.h>
int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
int main(void) {
  int a[2] = {2, 1};
  qsort(a, 2, sizeof(int), cmp);
  return a[0];
}
```

FTLC exits 1; Rux exits with a segmentation fault (139).  The lowering matches
FTLC's id representation; the external call boundary needs an address/thunk.

## Static assertion is refused by `meta.rux`

The lowering accepts `_Static_assert` and `static_assert` at file scope and
inside functions, but the driver's metadata parser has no case for it and
exits 3:

```c
_Static_assert(sizeof(int) == 4, "int");
int main(void) { static_assert(sizeof(short) == 2, "short"); return 0; }
```

FTLC compiles and runs this; Rux `lower` succeeds, `meta` and the driver exit 3.

## External struct return ABI (`div` / `ldiv`)

A call to a libc function returning a small struct by value uses the hidden
sret pointer convention, but libc returns the two words in registers:

```c
#include <stdlib.h>
int main(void) { div_t q = div(17, 5); return q.quot * 10 + q.rem; }
```

FTLC exits 32; Rux exits 0 (the returned struct is garbage).  `lower` emits
exactly the same `Call @div %slot, 17, 5` IR as `lower-ref`; the backend call
boundary needs to match the external ABI.

## Block-scope function declarations are refused by `meta.rux`

`ccast` and the lowering accept a function prototype inside a block (with or
without `extern`), but the driver's local-declaration parser still fails on
`DK_FUNC`:

```c
int twice(int x) { return x * 2; }
int main(void) { int twice(int); return twice(5); }
```

FTLC and Rux `lower` both emit the call (`lower` matches `lower-ref`); Rux
`meta` and the driver exit 3.  A multi-file test using `extern int puts(...)`
inside a block hits the same driver failure.

## Global and static float constant expressions are refused by `meta.rux`

`lower` evaluates floating-point constant initializers, but the driver's
metadata evaluator does not fold float expressions and exits 3:

```c
double d = 2.0 * 3.5 + 1.0;
float f = 1.5f / 0.5f;
int main(void) { return (int)(d + f); }
```

FTLC and Rux `lower` both accept the program; Rux `meta` and the driver exit 3.
The same happens for a static local `static double d = 1.5 * 2.0;`.

## Global function pointer to a libc function is not dispatched

A function pointer initialized from an external function (like `puts`) is
stored as an id, but the call's dispatcher has no arm for an undefined
function, so the call is skipped:

```c
#include <stdio.h>
int (*fp)(const char *) = puts;
int main(void) { fp("hi"); return 0; }
```

FTLC prints `hi`; Rux prints nothing and exits 0.  The same limitation applies
to any function pointer whose target is not defined in the same translation
unit.

## `ccelf` symbol table runs out of space linking the Lua interpreter

Linking the 33 Lua 5.4 objects with `ccelf` exits 4 with `ccelf: out of space`.
The objects carry 12364 symbols (the `.LfN_bM` labels of every block are local
symbols too), while `NSYMMAX` in `rux/ccelf/ccelf.rux` is 8192 and the `symf`
arena is sized for that limit; `parse_symbols` also rejects an object with more
than 8000 symbols.  Raising `NSYMMAX` to 32768 and enlarging `symf` to
163840 words makes the link succeed and the interpreter run.  (The exact
number is not Lua-specific: any link whose combined symbol table passes 8192
entries hits the same diagnostic.)

## `fpnorm.awk` leaks per-function value state between functions

`fpval`, `maybeid` and `slotid` in `rux/ccdriver/fpnorm.awk` are keyed by IR
value ids, which restart at 0 in every function, but they are never cleared at
a `func` line.  In Lua's `lstrlib.c`, an earlier function marks `fpval[42]`;
then in `str_format` the comparison

```c
if (*strfrmt != '%')
```

has IR `%42:i32 = Load.si8 %41; %43:i32 = Ne %42, 37`.  Because 37 is the
metadata `fnid` of `str_reverse` (a function id in `fgid`), the stale `fpval`
state makes `fpnorm` rewrite the constant 37 to `GlobalAddr` of `str_reverse`,
so the comparison never matches `'%'`.  The Lua program

```lua
print(string.format("%d", 42))
```

prints `%d` instead of `42` (and `string.format(123)` returns `"123"`).  The
three sets should be reset at each `func` line.

## `fpnorm.awk` compares function ids against function addresses in id-to-address chains

A conditional function pointer passed to an external function is stored in a
no-TBAA temp by the lowering (`Store.i64 %slot, 16`/`17`, `Load.si64 %slot`),
and `fid_to_addr` then emits an id-to-address chain such as

```
%11:i64 = Load.si64 %2
%12:i32 = Eq %11, 21
%13:i64 = GlobalAddr #13
%14:i64 = Select %12, %13, 0
```

The `Eq` tests the id value 21, while the `Select` arm is already an address.
`fpnorm` marks `%11` as `fpval` (because it is a `Load.si64` from a slot that
stored a function id) and rewrites 21 to `GlobalAddr #13`; every comparison in
the chain is then id-vs-address and fails, so the chain returns 0.  Lua's
`utf8.codes("aé")` crashes jumping to id 0x11, and the equivalent C program

```c
#include <stdio.h>
#include <stdlib.h>
static int up(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static int down(const void *a, const void *b) { return *(const int *)b - *(const int *)a; }
int main(int argc, char **argv) {
  int a[4] = {3, 1, 4, 2};
  qsort(a, 4, sizeof(int), argc > 1 ? up : down);
  printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
  return 0;
}
```

segfaults (FTLC prints `4 3 2 1` and exits 0).  Values loaded from an id temp
must be kept as ids when compared with numeric ids (or both sides converted
consistently).

## `ccemit` writes 8 bytes for a 32-bit volatile local

`volatile int u = strlen(buf);` is lowered as `Syscall 0, %slot, %value` with
a 4-byte `Alloca`.  `ccemit` emits the atomic store as a full 8-byte `movq` to
the slot, overwriting the next 4 bytes of an adjacent `char` array:

```c
#include <stdio.h>
#include <string.h>
int main(void) {
  const char *zs = "hello hello hello zlib world";
  char ubuf[256];
  strcpy(ubuf, zs);
  volatile int u = (int)strlen(ubuf);
  int d = strcmp(ubuf, zs);
  printf("u=%d d=%d\n", u, d);
  return 0;
}
```

FTLC prints `u=28 d=0`; Rux prints `u=28 d=-104` because the qword store to
`u` zeroes the first bytes of `ubuf`.
