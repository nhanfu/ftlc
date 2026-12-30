# hoist_loop_invariants in Rux (partial port)

`hoist_loop_invariants.rux` reads the IR text printed by FTLC (`--emit-ir`, or `rux/ccir-ref` style before/after
text from `irpass-ref hoist_loop_invariants FILE.c --before`), runs a port of FTLC's `hoist_loop_invariants` on every
function, and prints the module again. The reference is FTLC 0.4.28, `src/ir/licm.cpp` (521 lines), with helpers from
`src/ir/cfg.cpp`, `util.h`, `alias.cpp`.

## Ported

- Block order: the printed order must already be the reverse postorder from the entry (FTLC's `compute_rpo` would
  reorder it otherwise); anything else exits 3.
- Dominators (iterative, over that order), back edges, loop bodies, loop headers with one outside predecessor.
- The walk of `hoist_all` over the body in position order, moving instructions to the preheader before its terminator.
- `dedicated_preheader`: a new block `Br h` on the edge from a `CondBr` predecessor, retargeted terminator, header
  predecessors and phi operands. Its placement before the header is done when the pass changed the function; if no
  instruction moved, FTLC leaves the block unplaced at the end of the function, and that case exits 3.
- The second walk and the `reassociate_for_licm` guard: any Add/Sub/Shl that FTLC's reassociation could rewrite
  exits 3 (the test is wider than FTLC's).

## Refused (exit 3)

- Invariant `Load`, `Call`, division, and pure ops other than the integer set (FP, vector, `Select`, `Ovf`, ...).
  FTLC hoists some loads (`dereferenceable_at`, `in_object`, dominance over exits) and not others (`clobbers_load`,
  which needs the alias analysis in `alias.cpp`).
- Any invariant candidate with a numeric operand. FTLC's constant instruction may sit in the loop body, which makes the
  instruction variant; the text does not show where constants live.
- Switch in a function that has a loop; blocks not reachable from the entry; a CondBr with equal targets.

## Status

- Compiles and verifies: `ruxc` with no `--allow-unverified`.
- `cmp.sh hoist_loop_invariants` (with `EXTRA` = `tests`): `same=0 diff=0 unsupported=53`. Every module of the corpus
  contains `__ftl_flush_raw`, whose loop has an invariant load that the port refuses, so no module is processed.
- `tests/l1.c`..`tests/l5.c` are the target programs. An experiment (not committed) that skipped the load refusal and
  the constant refusal matched FTLC byte for byte on `l1.c`, which covers preheader creation and placement, the
  runtime functions, and the walk order. It hoists `Shl`/`Mul` with constant operands, which FTLC does not (see above),
  so it is not a valid port.

## What would close the gap

Port `AliasInfo` (`alias.cpp`: class assignment, `escapes_`, `addressable`, `roots_of`), `MemoryWrites` (`alias.cpp`),
`dereferenceable_at` and `in_object` (`licm.cpp`), and `runs_on_entry`. Constants need the block of each `Const`
instruction, which is not in the text: that needs a printer change in FTLC (or a second reference dump).
