# ccfn-fold_double_negations

FTLC 0.4.28's `fold_double_negations` (`src/ir/pipeline.cpp`), which it runs at
`-O0`: a comparison with zero of a comparison with zero of an int comparison
(`!!x`, `!(x) == 0`), and `!= 0` of a zero-extended one, become the comparison
itself, and the values then unused between them are dropped.

A text filter on the plain format. `rux/ccdriver/ftlc-rux.sh` runs it on
`raw.ir` at `-O0`, after `merge_zero_fills`.

`irpass-ref` does not offer this step, so there is no IR comparison. Driver
test: `ccdriver/tests/628_double_negations.c`.
