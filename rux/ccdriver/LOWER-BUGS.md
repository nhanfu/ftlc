# Failures in the lowering/frontend found while testing `ccdriver`

The compiler follows `ftlc-rux.sh` -> `rux/ccast`/`rux/ccsema` (`lower`) ->
`rux/ccemit`. These are current failures that belong to the untouched
neighboring modules (`rux/ccast`, `rux/ccsema`, `rux/irlib`) or to their
frontend parsers; the test suite in `rux/ccdriver/tests/` keeps all its
programs passing by avoiding these shapes (the driver works around the
missing-`main` reachability limit with a synthetic `main`, see README). The struct-by-value, repeated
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

## `rux/ccast`/`rux/ccsema`: more than 16 function parameters or call arguments are rejected

Both `lower` and `rux/ccdriver/meta.rux` exit 3 for a function with 17 or more
parameters, while 16 parameters work:

```c
int f(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
      int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15,
      int a16) { return a0 + a16; }
int main(void) { return f(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17); }
```

The same limit applies to call arguments: a call with 17 arguments (including
variadic arguments) also makes both `lower` and `meta.rux` exit 3, while 16
work. `rux/cctests/reduced` and the larger tests keep calls within 16
arguments.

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

## `rux/ccast`: `LL`/`ULL` integer literal suffixes are rejected

Integer constants with the `LL` or `ULL` suffix fail in both `lower` and
`meta.rux` with exit 3, while `L`/`UL` work:

```c
#include <stdint.h>
int main(void) { int64_t c = 9223372036854775807LL; return (int)c; }
```

(`4294967296LL` and `0x7fffffffffffffffLL` fail too; `9223372036854775807L`
parses.)  The `int64_t` test uses `INT64_MAX` and `INT64_C`, whose glibc
expansions use `L`, so it avoids this parser fault.

## `rux/ccast`: glibc C23 `_Generic` string macros are rejected

Because the predefined macros advertise `__STDC_VERSION__ 202311L`, glibc's
`string.h` defines `strchr`, `strrchr`, `strstr`, `memchr` and `strpbrk` as
`_Generic` macros (`__glibc_const_generic`).  `rux/ccast` has no `_Generic`
expression support, so programs using either form fail in `lower` and `meta`
with exit 3:

```c
#include <string.h>
int main(void) {
  char a[8];
  strcpy(a, "hello");
  char *p = strchr(a, 'e');
  return p != 0;
}
```

The string-header test avoids these five functions and uses the remaining
`string.h` APIs directly.

## `rux/ccsema`: a unit without `main` is refused, and only `main`-reachable functions are lowered

`lower` (and `meta.rux`'s companion lowering model) refuses a translation unit
that does not define `main`, even for `-c` object compilation, and for a unit
with `main` it emits only functions reachable from `main`:

```c
int helper(int x) { return x + 1; }
```

`lower` exits 3 with no output. FTLC compiles this to an object and links it
into a multi-file program. The same reachability rule drops an exported
function in a unit with `main` when `main` does not call it, although another
translation unit may call it. `rux/ccdriver/ftlc-rux.sh` works around both by
lowering a synthetic `main` that calls every defined function and then removing
that function from the IR; the front end itself should lower all externally
visible definitions for multi-file builds.

## `rux/ccast`/`rux/ccsema`: implicit function declarations are rejected

FTLC accepts a call to a function with no prototype in scope (implicit `int`
declaration, with a warning), but `rux/ccast` refuses to lower it:

```c
static int helper(int n) { return n * 2; }
int main(void) { return helper(3); } /* fine with the definition */

/* in another file, with only this: */
int main(void) { return geta(); } /* no declaration of geta */
```

A multi-file translation unit that omits the `int geta(void);` declaration from
its headers fails in `lower` with exit 3; FTLC builds and runs it. The test
project declares all cross-file functions in its shared header.

The driver now defines `_DEFAULT_SOURCE` before user options so glibc declares
the POSIX/misc functions that the train programs use (`clock_gettime`,
`mkstemp`, `realpath`, `strsep`); calls whose header is not included at all
(such as `mbstowcs` without `stdlib.h` in `train/text.c`) still hit this limit.

## `rux/ccast`: wide string literals are rejected

Wide string literals are not accepted by the lexer/parser (wide character
constants do work):

```c
int main(void) { return L"A"[0]; }
```

FTLC compiles this and exits with 65; `rux/ccdriver/ftlc-rux.sh` exits 3.
`train/text.c` uses `wcscmp(w, L"wide")` and cannot be built for this reason.

## `rux/ccast`/`rux/ccsema`: `long double` is lowered as `double`

The type system maps `long double` to `TY_F64`, so both precision and the
System V variadic ABI for `%Lf` are lost:

```c
#include <stdio.h>
int main(void) { long double x = 3.14159L; printf("%Lf\n", x); return 0; }
```

FTLC prints `3.141590`; the Rux pipeline prints `-nan`. `sizeof(long double)` is
8 instead of 16. `train/math.c` and `train/printf.c` differ only on their
`long double` output lines for this reason.

## `rux/ccast`: `__int128` declarations are rejected

`__int128` is not a known type, which also breaks GNU-exposed headers such as
`linux/types.h` (`typedef signed __int128 __s128;`, reached through
`sys/stat.h` with `_GNU_SOURCE`):

```c
int main(void) { __int128 x = 1; return (int)x; }
```

FTLC builds it; `rux/ccdriver/ftlc-rux.sh` exits 3. The driver's
`_DEFAULT_SOURCE` choice keeps the GNU `statx`/`linux/types.h` include out of
the normal build; user code that asks for `_GNU_SOURCE` still hits this.

## `rux/pp`/`rux/ccast`: x86 intrinsic headers are not supported

Including `immintrin.h` stops in `rux/pp` with exit 1 unless `--intrinsics FILE`
is passed; the driver does not pass it, and vector types/intrinsics have no
lowering or `ccemit` support:

```c
#include <immintrin.h>
int main(void) { return 0; }
```

FTLC builds and runs it; `rux/ccdriver/ftlc-rux.sh` exits 1 from `pp`.
`train/simd.c` is blocked here.

## `rux/ccast`/`rux/ccsema`: `_Static_assert` is rejected

Static assertions are parsed by neither the metadata parser nor the lowering
front end:

```c
_Static_assert(sizeof(int) == 4, "int size");
int main(void) { return 0; }
```

FTLC builds and runs it; `rux/ccdriver/ftlc-rux.sh` exits 3 from `lower` (and
`meta.rux`).  The test suite avoids `_Static_assert`.

## `rux/cccast`: GNU range designators are rejected

The GNU extension `[first ... last]` in an array initializer stops the
front end, while single positional designators work:

```c
int main(void) {
  int a[10] = {[0 ... 4] = 7, [5 ... 9] = 3};
  return a[3];
}
```

FTLC compiles it; the Rux pipeline exits 3 from `lower`.

## `rux/ccast`: `typeof` is rejected

GNU `typeof` declarations are not accepted by the parser:

```c
int main(void) { int x = 1; typeof(x) y = x; return y; }
```

FTLC builds it and exits 1; the Rux pipeline exits 3.

## `rux/ccast`: `regex.h` cannot be parsed

Including the glibc regular-expression header fails in `lower`/`meta.rux`
even for an empty program:

```c
#include <regex.h>
int main(void) { regex_t r; return 0; }
```

FTLC builds it; the Rux pipeline exits 3.  `regcomp`, `regexec` and the rest
of the header are therefore unavailable; `93_libc_misc.c` tests the POSIX
APIs with headers that do parse (`fnmatch.h`, `time.h`, `errno.h`).

## `rux/ccast`: `complex.h` and `tgmath.h` cannot be parsed

`#include <complex.h>` and `#include <tgmath.h>` both make the front end exit
3 (for example `double complex z = 1.0 + 2.0 * I;`), although plain floating
point and the `double`/`float` math functions work:

```c
#include <complex.h>
int main(void) { double complex z = 1.0 + 2.0 * I; return (int)creal(z); }
```

FTLC builds it; the Rux pipeline exits 3.

## `rux/ccast`: common compiler builtins are not declared

`__builtin_memcpy` (and similar compiler builtins not rewritten by the
predefined header) is treated as an undeclared function call and rejected,
while FTLC expands it:

```c
#include <string.h>
int main(void) {
  char a[8], b[8];
  __builtin_memcpy(a, b, 8);
  return a[0];
}
```

FTLC compiles it; the Rux pipeline exits 3 from `lower`.

## `rux/ccast/inc`: `stdatomic.h` is not provided

The driver now supplies minimal `stdalign.h` and `stdnoreturn.h` headers of
its own under `rux/ccdriver/inc`, but `rux/ccast/inc` has no `stdatomic.h`,
so the standard atomic types and operations remain unavailable:

```c
#include <stdatomic.h>
int main(void) { atomic_int x = 1; return atomic_load(&x); }
```

FTLC builds it; the Rux pipeline exits 3.


## `rux/ccast`/`rux/ccsema`: computed goto and label addresses are rejected

GNU label addresses (`&&label`) and computed `goto *ptr` are not parsed by
`rux/ccast`, so both `lower` and `meta.rux` exit 3 while FTLC builds the
program:

```c
int run(const char *p) {
  static void *tab[] = { &&a, &&b };
  goto *tab[*p == 'a' ? 0 : 1];
a: return 1;
b: return 2;
}
int main(void) { return run("a"); }
```

The reduced program is `rux/cctests/reduced/computed_goto.c`.

## `rux/ccsema`: structs passed through `...` and `va_arg` are refused

Passing a struct through a variadic argument list and retrieving it with
`va_arg(ap, struct S)` is accepted by FTLC but `lower` exits 3:

```c
#include <stdarg.h>
struct S { long a; long b; double c; };
long take(int n, ...) {
  va_list ap; va_start(ap, n);
  struct S x = va_arg(ap, struct S);
  va_end(ap);
  return x.a + x.b + (long)x.c;
}
int main(void) {
  struct S x = { 1, 2, 3.5 };
  return (int)take(1, x);
}
```

`rux/cctests/reduced/va_struct.c` covers this.

## `rux/ccsema`: small struct returns across translation units use different ABIs

A function definition returning a struct uses a hidden result pointer
parameter for every struct size, so its IR looks like
`func make_tiny(i64, i32) -> void` (hidden pointer first). An external call
returning a struct of size 8 or less instead takes the C ABI path
(`is_ext && ty_size <= 8`) and expects the value in `rax`, with no hidden
pointer: caller IR is `%r:i64 = Call @make_tiny 9`. Linking a caller in one
file with such a definition in another crashes because the callee stores
through the integer argument as a pointer. Single-file builds work because
both sides use the hidden pointer path. Reproduce with two files:

```c
/* lib.c */
struct Tiny { char a[3]; };
struct Tiny make_tiny(int x) {
  struct Tiny t; t.a[0] = x; t.a[1] = x + 1; t.a[2] = x + 2; return t;
}
/* main.c */
struct Tiny { char a[3]; };
struct Tiny make_tiny(int);
int main(void) { struct Tiny t = make_tiny(9); return t.a[2]; }
```

FTLC links and exits 11; the Rux pipeline segfaults. `rux/ccdriver/tests/95_big_struct_abi.c`
covers small struct returns within one file and `bigstruct_multi` uses
structs larger than 8 bytes across files.

## `rux/ccsema`: function pointers to libc variadic functions receive a packed frame

Every variadic call, including a call through a function pointer, is lowered
with `ccsema`'s packed argument array (a pointer passed as an extra
argument), and every user variadic function is compiled to expect that
packed frame. A function pointer to a libc variadic function such as
`int (*pf)(const char *, ...) = printf;` therefore passes the packed frame
pointer as the first variadic argument instead of the System V arguments.
The reverse is also true: libc expects System V arguments while our user
variadic functions expect the packed frame, so no single call-site ABI can
serve both targets. `rux/cctests/reduced/fnptr_variadic.c` reproduces the
wrong output.

## `rux/ccast`/`rux/ccsema`: `long double` (again)

`rux/cctests/reduced/long_double.c` records the `long double` type and
variadic `va_arg(ap, long double)` failure described above; `sizeof` is 8
and `%Lf` / long double arithmetic print wrong values.
