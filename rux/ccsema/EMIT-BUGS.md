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
The same metadata parser failure happens for a file-scope const bound and for
constant expressions built from a const variable, although `lower` accepts
them:

```c
#include <stdio.h>
const int ci = 7;
int arr[ci];
int main(void) { printf("%d %d\n", ci, (int)sizeof(arr)); return 0; }
```

```c
#include <stdio.h>
static const long cl = 123456789012L;
char buf[cl / 1000000000L];
int main(void) { printf("%ld %d\n", cl, (int)sizeof(buf)); return 0; }
```

FTLC accepts both; Rux `meta` exits 3.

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
