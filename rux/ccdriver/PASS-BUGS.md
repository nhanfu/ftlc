# Pass problems found while wiring `-O1`

Inputs here are compiled by `rux/ccdriver/ftlc-rux.sh FILE.c -o OUT -O1`;
expected exit status is the `-O0`/FTLC result unless noted. Passes that are
simply skipped on an unsupported shape by the driver fallback are listed only
when they are left out of the pipeline.

## Wrong passes (left out)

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
