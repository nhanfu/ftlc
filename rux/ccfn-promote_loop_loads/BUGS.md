# promote_loop_loads port: known differences

## 1. A callee that grows is taken as hot (not reproducible from the printed IR)

FTLC's `promote_loop_loads` treats a write to unknown memory in a block as rare when the block is cold, when a call in the
block has the `Cold` callee attribute, or when a call in the block has a callee with `grows` set
(`src/ir/loadpromote.cpp`, the `rare` test). `grows` is set only for the vector-grow runtime functions
(`src/ir/lower.cpp`, `irf->grows`), and the printed IR (`IRREF_FULL=1`) does not carry it, so the port cannot test it.
The port treats such a call as hot, which skips the loop. FTLC may promote loads in that loop, so the outputs can differ.

- Reproducer: a loop whose body, in a cold block or with a `grows` callee, calls the vector-grow runtime (reached from C++
  `std::vector` growth, not from the C corpus). The C corpus in `rux/ccir/tests` and `rux/ccfn-promote_loop_loads/tests`
  contains no such call, so `cmp.sh` does not exercise it.
- Expected: FTLC's output (`irpass-ref promote_loop_loads F.c --after`).
- Actual: the port's output equals its input for that loop.
- Ruled out: the Cold attribute (tested, `st_cold_call.c`, `st_cold_mixed.c`, `st_cold_inner.c` match); a cold block
  (`st_cold_block.c` matches, though FTLC leaves that loop unchanged, so it does not discriminate).
- What would settle it: a printed `grows` fact in the full format (a change to FTLC's printer, which is read-only here).
