# Pass problems found while wiring `-O1`

Inputs here are compiled by `rux/ccdriver/ftlc-rux.sh FILE.c -o OUT -O1`;
expected exit status is the `-O0`/FTLC result unless noted. All ported passes
are now in the `-O1` list.

## Included passes that skip some inputs

These passes are in the `-O1` list; when they exit non-zero on an unsupported
shape the driver keeps the previous IR and continues. Examples found while
testing:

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

## Fixed pass fault: negative zero constants

`ccfn-fold_ranged_checks` parsed the printed operand `-0` as the integer 0 and
printed it back as `0`, so `double z = -0.0` became `+0.0` at `-O1` while
`-O0` preserved the sign. It now keeps the original `-0` token for that printed
constant. `rux/ccdriver/tests/60_float_prec.c` covers the `-O0`/`-O1` match.
