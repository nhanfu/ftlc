# Pass problems found while wiring `-O1`

## Disabled pass: `ccfn-hoist_loop_invariants` needs full-format facts

The port reads the full-format memory/alias summary, callee attributes and
block facts. The driver supplies only `meta.rux` module/global/string lines
with plain lowering IR, so absent facts default to "readonly call" and
"nothing written". The pass then hoists calls and loads out of loops, which
miscompiled `rux/ccdriver/tests/interp` (`parse_args` hoisted `parse_expr` and
loads out of its loop). The pass is omitted from `opt_passes` in
`ftlc-rux.sh` until those full-format facts are available to the driver.

Inputs here are compiled by `rux/ccdriver/ftlc-rux.sh FILE.c -o OUT -O1`;
expected exit status is the `-O0`/FTLC result unless noted.

## Trimmed pass list for the plain lowering pipeline

The `-O1` list in `ftlc-rux.sh` now keeps only the 19 pass entries that change
IR on the real corpus and benchmarks and do not require missing full-format
facts: `ccir-mem2reg`, `ccfn-simplify_cfg`, `ccfn-fold_constant_branches`,
`ccir-branches`, `ccfn-fold_known_compares`, `ccfn-eliminate_dead_code`,
`ccir-tailrec`, `ccfn-widen_counted_extensions`, `ccfn-combine_byte_loads`,
`ccfn-combine_byte_stores`, `ccfn-widen_sign_extensions`,
`ccfn-eliminate_dead_stores`, `ccfn-reassociate_by_height`, `ccir-extend` and
`ccfn-sink_single_uses` (several in the FTLC order appear twice). The others
were either no-ops on all large test units, failed with exit 3 on the plain
metadata, or were the disabled passes above. This cut `-O1` project compile
time from about 320-470 ms to 160-230 ms with the same benchmark code shape.

## Disabled pass: `ccfn-fold_unwritten_globals` changes test results

Added to the `-O1` list and then dropped: with it enabled,
`64_stdio.c` exited 91 instead of 17, `71_varargs_libc.c` crashed with
SIGSEGV, `interp` exited 1 instead of 0, and `project_multi` exited 38
instead of 40 at `-O1`/`-O2`.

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
