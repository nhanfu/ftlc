# Bugs found by rux/cctests

Each section is one program that fails (under the options of its `Opts:` line) and is not fixed here. `run.sh` reads the
`## NAME` headings and the `Opts:` lines; a failure that is not listed makes it exit 1. The stage is the one that
produces the wrong result or refusal, as far as the IR and the driver's exit status show. Reduced programs are in
`reduced/`. The driver's stages exit with 10 (pp), 11 (pf), 12 (meta), 13 (lower), 14 (va); see `rux/ccdriver/ftlc-rux.sh`.

