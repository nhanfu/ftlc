# Bugs found by rux/cctests

Each section is one program that fails (under the options of its `Opts:` line) and is not fixed here. `run.sh` reads the
`## NAME` headings and the `Opts:` lines; a failure that is not listed makes it exit 1. The stage is the one that
produces the wrong result or refusal, as far as the IR and the driver's exit status show. Reduced programs are in
`reduced/`. The driver's stages exit with 10 (pp), 11 (pf), 12 (meta), 13 (lower), 14 (va); see `rux/ccdriver/ftlc-rux.sh`.

## 33_vfprintf_wrap

Opts: -O0 -O1
Reduced: `reduced/va_int.c` (the same forwarding, with `vfprintf`).
Stage: ccemit. `vprintf` gets a real va_list (fixed in ccemit, see `rux/ccemit/parts/abi.rux`), but `vfprintf`,
`vsprintf` and `vsnprintf` are not wrapped: the proof slice of ruxc ran out of space when they were added, so they still
get the packed frame as their va_list.
