# ccfn-merge_zero_fills

FTLC 0.4.28's `merge_zero_fills` (`src/ir/pipeline.cpp`), which it runs at
`-O0`: a 4 or 8 byte zero that another store to the same address overwrites
within the next 7 instructions is dropped, and a 4 byte value that overwrites
an 8 byte zero is stored zero-extended.

A text filter on the plain format. `rux/ccdriver/ftlc-rux.sh` runs it on
`raw.ir` at `-O0`.

`pd.py --only ccfn-merge_zero_fills` against `irpass-ref` on the ccdriver,
ccemit, cctests and local tests: 1356 results the same (12 of them changed),
no differences; `216_large_globals.c` is too large for the filter, which then
leaves its input as it was. Driver test: `ccdriver/tests/626_zero_fills.c`.
