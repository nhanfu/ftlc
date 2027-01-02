# hoist_loop_invariants in Rux

`hoist_loop_invariants.rux` is FTLC 0.4.28's `hoist_loop_invariants` (`src/ir/licm.cpp`, the `calls_only = false`
case) ported to Rux. It reads the full IR text that `IRREF_FULL=1 irpass-ref hoist_loop_invariants FILE.c --before`
prints (the reader is `rux/ccfull/ccfull.rux`), runs the pass on every function, and prints the module in the plain
format. The helpers it ports are from `alias.cpp` (classes, roots, arg-based offsets, the memory summary), `cfg.cpp`
(RPO check, dominators, loop entries and bodies, `dedicated_preheader`, `runs_on_entry`) and `util.h`.

## What is ported

- The RPO check: the block order must be the reverse postorder of the DFS from the entry, every block reached, else
  exit 3. Dominators are computed over that order (iterative).
- Alias classes (`ctor_inst`, the rounds of `al_ctor`), the memory summary (`mw_add`, `clobbers_load`,
  `reads_unwritten`), roots and arg-based offsets.
- `dereferenceable_at`, `in_object`, `runs_on_entry`, `may_not_return`, the growth scan of a vector buffer.
- The walk of `hoist_all` (loads, pure ops, divisions, readonly and pure calls, `reuse_guard_call`), the
  `reassociate_for_licm` rewrites, `hoist_into_guard`.
- Preheaders: `dedicated_preheader`, their placement before the header (`place_preheaders`), the renumbering of ids
  and rpo, and the unplaced block at the end when nothing changed.
- Switches (successors are the default and then the case targets, in printed order).

## Input without facts

A `; facts none` line before the functions (the driver adds it) says the IR
carries no alias or callee facts. Then only global and string addresses and
non-trapping arithmetic are hoisted; loads, calls, divisions and vector ops
stay, and neither reassociation nor hoisting into a guard runs.

## Refused (exit 3)

- A profiled function, an RPO mismatch, an unreachable block, a CondBr with equal targets.
- `FFma` (its check depends on the target), `VMem`, `CallHi`, 256- and 512-bit vector types.
- A rewrite that needs constant folding (`entry_const`): both operands of a new instruction are constants.

## Assumption

`needs_cpu_check` for `VOp` and `GOp` depends on the target ISA, which the text does not show. The port assumes the
default target (no AVX2, so `vectors_free` is false) and treats them as checked: they hoist only where the function is
entered. The corpus agrees with this.

## Status

- Verified by `ruxc` without `--allow-unverified`: every index is proved in bounds.
- `FULL=1 EXTRA=$PWD/rux/ccfn-hoist_loop_invariants/tests sh _run/cmp.sh hoist_loop_invariants <binary>`:
  `same=79 (of which FTLC changed the IR: 79 of 79) diff=0 unsupported=0`. The corpus is the 48 files of
  `rux/ccir/tests` and `rux/ccir-ref/tests` plus `tests/l1.c`..`tests/l5.c` and the 26 `tests/st_*.c` stress tests (loads and aliasing, calls, division, guards, big functions).

## Files

- `hoist_loop_invariants.rux`: the pass and the reader it is built on.
- `tests/l1.c`..`tests/l5.c`: loops with invariant multiplications, loads and globals.
- `tests/st_*.c`: stress tests for the aliasing, call, division, guard and size-limit paths; FTLC changes all of them.
