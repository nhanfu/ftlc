# Pass problems found while wiring `-O1`

Inputs here are compiled by `rux/ccdriver/ftlc-rux.sh FILE.c -o OUT -O1`;
expected exit status is the `-O0`/FTLC result unless noted. Passes that are
simply skipped on an unsupported shape by the driver fallback are listed only
when they are left out of the pipeline.

## Wrong passes (left out)

- `ccir-branches` (`rux/ccir-branches/ccir-branches.rux`): exits 0 but changes
  switch semantics or produces IR `ccemit` rejects.
  - `rux/ccdriver/tests/09_switch.c`: exit 22, expected 135.
  - `rux/ccemit/tests/13_switch.c`: pass exits 0, `ccemit` exits 3 on its
    output; expected exit 35.
  - `rux/ccemit/tests/14_switch_negative.c`: exit 116, expected 105.
  - `rux/ccemit/tests/19_mixed.c`: exit 197, expected 41.

- `ccfn-fold_constant_branches`
  (`rux/ccfn-fold_constant_branches/fold_constant_branches.rux`): exits 0 but
  emits a dangling successor after removing unreachable blocks.
  - `rux/ccemit/tests/13_switch.c`: after the pass the second `Switch` still
    names default `b13`, while blocks `b10`..`b15` were removed; `ccemit`
    exits 3 (expected exit 35).

## Full-format passes that refuse the lowered IR (left out)

The Rux lowering prints plain IR (bare numeric operands, no `Const`
instructions, no `; next_id`/callee keys). These passes exit 3 on plain or
`meta.rux`-prefixed lowered IR:

- `ccfn-forward_stores_through_joins`: `rux/ccdriver/tests/01_return.c`
  (pass exit 3).
- `ccfn-fold_dominated_branches`: `rux/ccdriver/tests/01_return.c` (pass exit 3).
- `ccfn-narrow_floats`: `rux/ccdriver/tests/01_return.c` (pass exit 3).
- `ccfn-promote_loop_loads`: `rux/ccdriver/tests/01_return.c` (pass exit 3).
- `ccfn-reassociate_loop_chains`: `rux/ccdriver/tests/01_return.c` (pass exit 3).
- `ccfn-widen_sign_extensions`: `rux/ccdriver/tests/04_arith.c` (and
  `01_return.c`), pass exit 3 (`next_id`/plain-constant checks).

## Backend incompatibility (left out)

- `ccir-mem2reg` (`rux/ccir-mem2reg/ccir-mem2reg.rux`, `promote_allocas`):
  introduces `Phi` values; `ccemit` rejects them with exit 3, e.g. on
  `rux/ccdriver/tests/05_branch.c`.

## Included passes that skip some inputs

These passes are in the `-O1` list; when they exit non-zero the driver keeps
the previous IR and continues. Examples found while testing:

- `ccfn-combine_byte_stores`: exit 3 on `rux/ccdriver/tests/04_arith.c`
  (plain numeric constant operand).
- `ccfn-merge_constant_stores`: exit 3 on `rux/ccdriver/tests/18_floats.c`
  (float constant store, documented limitation of the port).
- `ccfn-eliminate_dead_stores`: exit 3 on pointer/global shapes, e.g.
  `rux/ccdriver/tests/08_pointers.c`.
- `ccfn-hoist_loop_invariants`, `ccfn-merge_loop_entries`,
  `ccfn-phi_join_reloads`, `ccfn-thread_constant_branches`: exit 3 on some
  non-RPO/low-level shapes (e.g. `rux/ccdriver/tests/05_branch.c`,
  `rux/ccemit/tests/13_switch.c`).
