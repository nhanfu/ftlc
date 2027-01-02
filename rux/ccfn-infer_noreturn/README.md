# ccfn-infer_noreturn

FTLC 0.4.28's `infer_noreturn` (`src/ir/jumpthread.cpp`), together with the cut
its `end_noreturn_blocks` then makes. A function that cannot reach a `Ret`
never returns, and neither does a call of `exit`, `abort`, `_Exit`, `_exit`,
`quick_exit`, `__assert_fail` or the two `__ftl_` ones. The block ends after
such a call and the blocks then unreachable go, so a function used only there
is not needed at link time.

It works on the whole module's plain format, and `rux/ccdriver/ftlc-rux.sh`
runs it on `raw.ir` at `-O1` and up. The plain text has no noreturn attribute,
so a `_Noreturn` function that is only declared is not seen. The cut block ends
in a bare `Ret`, as lowering writes the end after `__builtin_unreachable`
(ccemit does not take `Unreachable`). The existing
`ccfn-end_noreturn_blocks` needs facts the driver's IR does not carry, and
changes nothing there.

`irlib`'s reader takes a block's label for its position, and lowering leaves
labels out, so the pass first numbers the blocks by position.

Status 1 means there was nothing to cut; the driver then keeps its own text.

`irpass-ref` has no output to compare with: FTLC's pass only marks functions.
Tests: `tests/01_dead_after_exit.c` (links at `-O1` and `-O2`, as with FTLC) and
`ccdriver/tests/627_never_returns.c`.
