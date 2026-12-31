# ccfn-split_coroutines: status

Not ported. No `split_coroutines.rux` yet, so `cmp.sh split_coroutines BIN` has nothing to run. The corpus in
`tests/` is ready for when a port exists.

## Why no port yet

- Every coroutine input needs the inliner. The coroutine body (`__lambda1::operator()`) calls
  `__ftl_co_suspend_on`, which calls the marker `__ftl_co_suspend_point`. The driver (`split_coroutines`,
  `src/ir/coroutines.cpp`) inlines every call to a function that transitively reaches the marker, and it does that at
  every -O level. So the first thing the port must do is inline those calls.
- The harness default is `-O3` (`irref_level = 3`, `rux/ccir-ref/irpass_ref.cpp`). At level > 0 the pass also splices
  small callees into the coroutine (`splice_into_coroutine`), promotes allocas (`promote_allocas`, mem2reg), and drops
  uncalled functions from the module (`drop_uncalled_functions`). A port that skipped any of these would not match
  cmp.sh.

## What is missing, in FTLC 0.4.28 order

1. `Inliner` and `inline_call_sites` (`src/ir/inline.cpp`: class `Inliner` at lines 457-892, `inline_call_sites` at
   1525, `splice_into_coroutine` at 1530). They need `straight`, `may_copy_body`, `pins_frame`, `is_backend_builtin`.
2. `promote_allocas` (`src/ir/mem2reg.cpp`, 323 lines, and `src/ir/promote.cpp`), used at level > 0 by `CoroSplit::run`.
3. The module driver: entry and size-function pairing (`__ftl_co_entry<…>`, `__ftl_co_fsize<…>`), the suspend-caller
   closure, the per-coroutine inline rounds (at most 64), `drop_uncalled_functions` at level > 0.
4. `CoroSplit` (`src/ir/coroutines.cpp` lines 20-520): dispatch block, suspend-point cut, resume ordering, frame
   placement (`place_locals`, with `cyclic_blocks` at level > 0), dispatch switch, and `spill_values`.

`forward_invariant_locals` (same file) is a separate pass and already has its own folder (`rux/ccfn-forward_invariant_locals`).
Reuse it through `use`; do not copy it.

## The corpus (tests/)

`gen_loop.cpp`, `gen_branch.cpp`, `gen_arr.cpp`, `gen_nested.cpp`: C++20 generators with a yield in a loop, a yield on
both branches with a live local, a local array live across a suspend, and a nested loop with a yield. FTLC changes each
of them by 1150-1350 plain-format lines (checked with the reference at -O3, no options). `cmp.sh` only globs `*.c`, so
these need the same `.cpp`-aware comparison that `rux/ccfn-fold_exception_flag/check.sh` runs.
