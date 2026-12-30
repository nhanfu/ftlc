# ccdriver: compile one C file through the Rux pipeline

`ftlc-rux.sh` drives the Rux parts end to end:

```
C source -> rux/pp -> rux/ccsema/lower/lower.rux -> rux/ccemit -> as -> ld
```

No host C/C++ compiler is invoked. The only external tools are `as` and `ld`
(plus `sed` and `awk` for small text fixups described below).

## Usage

From the repository root:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-e2e \
rux/ccdriver/ftlc-rux.sh FILE.c -o OUT
```

`FILE.c` and `OUT` may be relative or absolute. Exit status is 0 on success;
otherwise the failing stage's status is returned (for example 3 when the
lowering or `ccemit` refuses the input).

## Build caching

The script builds `pp`, `lower` and `ccemit` with
`$RUL_LANG/rux/build/ruxc --lib=<root>/rux` when the binary is missing or older
than any `.rux` source of the module it uses. Binaries and `start.o` are put in
`${FTLC_RUX_BUILD:-$TMPDIR/ftlc-rux-build}`.

## Supported input

- `#define` object and function-like macros.
- `#include "local.h"` (the directory of the source file is also passed as
  `-I` so angle includes of local headers work).
- The integer C subset implemented by `rux/ccsema/lower` (arithmetic, locals,
  control flow, functions, pointers/arrays, enums/typedef/const/volatile).
- Calls to C library functions, in particular `putchar`, `abs` and `exit`.
  Linking is dynamic:

  ```sh
  ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o OUT start.o unit.o -lc
  ```

  `rux/ccemit/start.s` calls C library `exit` with `main`'s result so buffered
  stdout is flushed before the process ends. `ccemit` permits direct calls to
  symbols that are not defined in the IR module; the linker resolves them.
- String literals and globals are not lowered yet; programs using them fail
  with status 3.

## Fixups for current neighboring modules

Two small compatibility steps happen in the driver because the Rux modules it
must call do not handle them yet:

1. `rux/pp` emits `# line "file"` markers in its output, and `rux/ccast`'s
   lexer does not accept lines beginning with `#`. The driver strips lines
   starting with `#` before feeding the lowering. For local includes `pp` has
   already expanded the header, so only markers (and unresolved system include
   directives) are discarded.
2. `rux/ccsema/lower` refuses calls to functions that are declared but not
   defined in the translation unit, and does not accept `void` functions or
   parameters. So the driver prepends temporary stub definitions for
   `putchar`, `abs` and `exit` (unless the source defines them), rewrites a
   `void exit(...)` declaration to `int exit(...)`, lowers, and then removes
   the stub function bodies from the IR before `ccemit`. The calls remain as
   external `Call @putchar`, `Call @abs`, `Call @exit` instructions.

What would be better from the neighboring modules:

- `rux/ccast`: ignore `# line` directives in its lexer (or provide a
  preprocessed-text input mode), so `pp` output can be piped to lowering
  directly.
- `rux/ccsema`: lower calls to declared/undefined functions as direct calls
  without requiring a definition in the unit (the Plan's Task 9
  `c_undeclared_library_function`), and support `void` returns/parameters,
  removing the stub/IR-filter step.
- `rux/pp`: optionally suppress line markers for this pipeline (optional; the
  current fixup handles them).

## Tests

`check.sh` compiles every `tests/*.c` with `ftlc-rux.sh` and with the FTLC
reference binary (`FTLC_NOCACHE=1
/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2`), compares
exit status and stdout, prints `ccdriver: N passed, M failed` as the last line
and exits 1 on any failure:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-e2e \
sh rux/ccdriver/check.sh
```

The 15 programs cover return values, `#define`, local `#include` (macros
and a header function), arithmetic, branches, loops, calls/recursion,
pointers, switch, integer widths, and `putchar`/`abs`/`exit` (including a
`void exit` declaration) with stdout comparison.
