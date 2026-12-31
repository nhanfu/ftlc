# Bugs found by rux/cctests

Each section is one program that fails (under the options of its `Opts:` line) and is not fixed here. `run.sh` reads the
`## NAME` headings and the `Opts:` lines; a failure that is not listed makes it exit 1. The stage is the one that
produces the wrong result or refusal, as far as the IR and the driver's exit status show. Reduced programs are in
`reduced/`. The driver's stages exit with 10 (pp), 11 (pf), 12 (meta), 13 (lower), 14 (va); see `rux/ccdriver/ftlc-rux.sh`.


## computed_goto

Opts: -O0 -O1

`rux/ccast` does not parse GNU label addresses (`&&label`) or computed `goto *ptr`; `lower` and `meta.rux` exit 3. FTLC builds and runs the program.

## long_double

Opts: -O0 -O1

`rux/ccsema` maps `long double` to `double` (sizeof 8 instead of 16, wrong `%Lf` and `va_arg(ap, long double)`), a front-end type-system fault. See `rux/ccdriver/LOWER-BUGS.md`.

## va_struct

Opts: -O0 -O1

Passing a struct through `...` and reading it with `va_arg(ap, struct S)` is refused by `lower` (status 3), while FTLC compiles it.

## fnptr_variadic

Opts: -O0 -O1

`rux/ccsema` lowers every variadic call through a function pointer with its packed argument array; when the pointer targets a libc variadic function such as `printf`, the packed pointer arrives as the first variadic argument instead of the System V arguments. User variadic functions use the packed convention, so a backend cannot fix both conventions at one call site; front-end fault. See `rux/ccdriver/LOWER-BUGS.md`.
