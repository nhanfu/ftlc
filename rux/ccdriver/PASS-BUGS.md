# Pass problems found while wiring `-O1`/`-O2`

## Wired without facts: `ccfn-hoist_loop_invariants`

The port reads the full-format memory/alias summary, callee attributes and
block facts. The driver supplies only `meta.rux` module/global/string lines
with plain lowering IR, so absent facts default to "readonly call" and
"nothing written", and with them the pass hoisted calls and loads out of loops
(`tests/interp`, `tests/lz`, `97_static_locals_deep.c` failed at `-O1`/`-O2`).

The driver now runs it after `ccfn-merge_loop_entries` with a `; facts none`
line. In that mode only addresses and arithmetic move: no load, call, division
or vector operation, no reassociation and no hoisting into a guard. Loops whose
invariant operand is a load from a global therefore stay scalar until the
driver can supply the facts.

## Wrong pass: `ccfn-fold_unwritten_globals` changes test results

Tested at its FTLC module position (after `ccfn-combine_sincos`). With it
enabled, 12 builds in `rux/ccdriver/check.sh` failed at `-O1`/`-O2`:
`64_stdio.c` exited 91 instead of 17, `71_varargs_libc.c` crashed with
SIGSEGV, `98_fnptr_edges.c` exited 11 instead of 12, `fnptr_lib` crashed with
SIGSEGV, `interp` exited 1 instead of 0, and `project_multi` exited 38
instead of 40. It was removed; `ccir-constants` (the plain-format
`fold_unwritten_globals` restricted to runtime globals) is included at that
position instead and passes every check.

Inputs here are compiled by `rux/ccdriver/ftlc-rux.sh FILE.c -o OUT -O1`;
expected exit status is the `-O0`/FTLC result unless noted.

## Wired pass list

`opt_passes` in `ftlc-rux.sh` now follows the FTLC optimized pipeline order
with 74 entries (70 distinct pass programs; `eliminate_dead_code`,
`widen_sign_extensions`, `merge_constant_stores` and
`drop_stores_of_loaded_values` repeat where FTLC runs them more than once).
All `rux/ccdriver/check.sh`, `rux/ccemit/check.sh`, `rux/ccelf/check.sh` and
`rux/cctests/run.sh` programs pass at `-O0`/`-O1`/`-O2` after each added
group. Passes not in the optimized x86-64 pipeline are omitted:
`ccfn-lower_bit_builtins`, `ccfn-lower_mem_builtins` and
`ccfn-test_remainders_by_mask` are level-0-only, `ccfn-expand_ovf` runs only
when the target has no overflow flags, and `ccfn-forward_invariant_locals`
runs only after coroutine splitting.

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

## Fixed pass fault: 64-bit literals typed as 32-bit

`ccfn-thread_decided_branches` took `Switch -3, default bD,
18446744073709551613: bC` to the default, so at `-O1`
`switch ((x, -3LL)) { case -3: ... }` ran the default, and it took
`Eq -1, 4294967295` to be true. Fixed in b9c07fbc; its `BUGS.md` records the
one case still guessed. Test: `ccfn-thread_decided_branches/tests/st_33_switch_long_negative.c`.

## Open: block labels with gaps in `irlib`

`irlib`'s reader takes a block's label for its position, and lowering leaves
labels out (`b33` followed by `b37`). A pass that follows branches on such text
can read the wrong block: `ccfn-order_blocks` run by hand on the `irprep`
output of `tests/204_statement_expr.c` prints branches to `b-1`. No driver test
fails from it. `ccfn-infer_noreturn` numbers the blocks by position first;
doing that in `irlib`'s reader would cover every pass.
