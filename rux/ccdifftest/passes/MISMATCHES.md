# IR pass mismatches against irpass-ref 0.4.28

## Triage, Jan 2 2027 (base f165e311)

Each row of the table below was rerun on its smallest input only, with the four preps of `pd.py`.

| row | verdict |
|---|---|
| `fold_dominated_branches` diff | real, **fixed**: `x < n` now decides `x <= n`. Over all 1846 test inputs: 7380 same, 4 arena (`216_large_globals.c`), 0 diff |
| `end_noreturn_blocks` diff | real, **fixed**: a program's own `exit` shared the runtime's name, so the callee record was the wrong one. Over all test inputs: 7384 same, 4 arena (`216_large_globals.c`), 0 diff |
| `promote_loop_loads`, `widen_sign_extensions` arena | not a pass bug: only the `; mem=T` lane note of `rux/irlib` differed; `pd.py` now ignores it on vector ops |
| `duplicate_small_joins`, `forward_invariant_locals`, `hoist_loop_invariants`, `if_convert`, `lower_builtin_calls`, `narrow_floats`, `propagate_constant_arguments`, `reassociate_by_height`, `simplify_cfg`, `thread_decided_branches` diff; `fold_constant_branches`, `simplify_cfg`, `widen_sign_extensions` plaindiff | no longer differs on that input |
| `fold_unwritten_globals`, `hoist_loop_invariants`, `merge_zero_stores`, `ccir-branches`, `ccir-constants`, `ccir-jumpthread`, `ccir-mem2reg`, `ccir-switch` plaindiff | still differs on plain input; not looked at (may be only missing facts) |

Not in the table, not triaged: a partial wider run at `8bd1686` (28000 of 199260 jobs) also reported differences in
`inline_calls` (1036, not checked whether it is the harness), `constant_local_tables`, `unroll_loops`, `vectorize`.
Some of its `diff` counts may be the lane note above.

## Callee lookup by name

`calls::callee` (`rux/irlib`) took the first function with the call's name; it now agrees with the call's runtime flag,
then picks the closest signature. On the 48 test inputs with shared names: `return_in_registers` 4 diffs to 0,
`register_args` 4 fewer plaindiffs, the other users unchanged.

The other four passes with their own lookup follow the same rule. Records that fit a call equally well (const and
non-const overloads print alike) are `calls::ties`: such a call gives no constant argument and proves no argument
uncaptured unless every tied record does. `propagate_constant_arguments` on 51 inputs with shared names: 76 diffs to 24,
all of them constants FTLC propagates and the port does not (6 inputs). `combine_sincos`, `hoist_loop_invariants` and
`eliminate_dead_stores` give the same results as before there; `eliminate_dead_stores` refuses 196 of those 204 runs,
so its change is hardly exercised.

## First run (older code)

Run stopped at 28000 of 37800 jobs; the counts are a lower bound and nobody has looked at them yet.
`diff` = the port's output differs on the full-format input (likelier a real bug). `plaindiff` = differs on plain
input after the full format was refused (may be only missing facts, not a bug). `arena` = exit 4.
Phi ids are renumbered before comparing. `pd.py` reruns it (see its usage line).

| pass | kind | count | smallest input | IRREF_PREP |
|---|---|---|---|---|
| ccfn-duplicate_small_joins | diff | 34 | `rux/ccfn-forward_stores_through_joins/tests/15_loop_header_back_store.c` | local_value_numbering,simplify,simplify_cfg |
| ccfn-end_noreturn_blocks | diff | 4 | `rux/ccdriver/tests/13_putchar_exit.c` | - |
| ccfn-fold_dominated_branches | diff | 4 | `rux/ccfn-fold_loop_bound_compares/tests/05_unsigned_guard.c` | - |
| ccfn-forward_invariant_locals | diff | 48 | `rux/ccfn-propagate_equalities/tests/13_ptr.c` | - |
| ccfn-hoist_loop_invariants | diff | 53 | `rux/ccdriver/tests/13_putchar_exit.c` | canonicalize_constants |
| ccfn-if_convert | diff | 25 | `rux/ccfn-propagate_equalities/tests/04_loop.c` | - |
| ccfn-lower_builtin_calls | diff | 24 | `rux/ccfn-lower_mem_builtins/tests/08_pow_used.c` | - |
| ccfn-narrow_floats | diff | 16 | `rux/ccfn-lower_mem_builtins/tests/08_pow_used.c` | - |
| ccfn-propagate_constant_arguments | diff | 12 | `rux/ccfn-hoist_loop_invariants/tests/l2.c` | - |
| ccfn-reassociate_by_height | diff | 6 | `rux/ccfn-promote_loop_loads/tests/13_many_cells.c` | local_value_numbering,simplify,simplify_cfg |
| ccfn-simplify_cfg | diff | 1 | `rux/ccdriver/tests/58_switch_programs.c` | local_value_numbering,simplify,simplify_cfg,form_switches,local_value_numbering,simplify,hoist_loop_invariants,eliminate_dead_code,simplify_cfg |
| ccfn-thread_decided_branches | diff | 78 | `rux/ccfn-combine_sincos/tests/sin_only.c` | - |
| ccfn-fold_constant_branches | plaindiff | 2 | `rux/ccfn-fold_constant_branches/tests/14_switch_same_succ.c` | canonicalize_constants |
| ccfn-fold_unwritten_globals | plaindiff | 96 | `rux/ccfn-forward_stores_through_joins/tests/09_diamond_double.c` | - |
| ccfn-hoist_loop_invariants | plaindiff | 17 | `rux/ccfn-reduce_counter_products/tests/02_shift_offset.c` | local_value_numbering,simplify,simplify_cfg |
| ccfn-merge_zero_stores | plaindiff | 4 | `rux/ccfn-promote_loop_loads/tests/02_array_carried.c` | - |
| ccfn-promote_loop_loads | arena | 4 | `rux/ccdriver/tests/91_printf_scan.c` | - |
| ccfn-simplify_cfg | plaindiff | 2 | `rux/ccdriver/tests/91_printf_scan.c` | - |
| ccfn-widen_sign_extensions | arena | 4 | `rux/ccdriver/tests/91_printf_scan.c` | - |
| ccfn-widen_sign_extensions | plaindiff | 20 | `rux/ccfn-merge_zero_stores/tests/z3_bigfill.c` | - |
| ccir-branches | plaindiff | 54 | `rux/ccfn-fold_dominated_branches/tests/03_shift_nonneg.c` | - |
| ccir-constants | plaindiff | 26 | `rux/ccfn-combine_sincos/tests/sin_only.c` | local_value_numbering,simplify,simplify_cfg |
| ccir-jumpthread | plaindiff | 126 | `rux/ccdriver/tests/13_putchar_exit.c` | local_value_numbering,simplify,simplify_cfg |
| ccir-mem2reg | plaindiff | 40 | `rux/ccdriver/tests/70_math.c` | - |
| ccir-switch | plaindiff | 1 | `rux/ccdriver/tests/91_printf_scan.c` | - |
