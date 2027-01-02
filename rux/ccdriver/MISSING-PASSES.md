# Steps with no Rux directory of the same name

The port comparison of 2027-01-02 listed 29 FTLC steps with no Rux
counterpart found by name. This is what each one is, checked against the port's
reference, FTLC 0.4.28. "Speed only" is judged from where and how the reference
calls the step; those were not each tested.

## Not in FTLC 0.4.28 (9)

Only in the newer `src/` of this repository, so outside the port's reference:
`carry_loop_values` (a64), `vectorize_permutations`, `vectorize_lanes`,
`drop_implied_tests`, `tighten_switches`, `form_switch_tables`,
`thread_state_machines`, `peel_hot_cases`, `fold_packed_bytes`.

## Nothing to port (3)

| step | why |
| --- | --- |
| `realign_locals` | folded into lowering: `ccsema/lower_func.rux` places over-aligned locals |
| `lower_target_ops` | not run on x86-64, which has all the target operations |
| `identical_functions` | a compile-time shortcut: identical functions get a copy of the code already made for the first, so the output is the same either way |

## Ported since (12)

| step | where |
| --- | --- |
| `drop_uncalled_functions` | `ccfn-drop_uncalled_functions`; before it, an unused static function calling an undefined one failed to link at every level |
| `fold_constant_conditions` | `ccfn-fold_constant_conditions`; before it, `if (sizeof(int) != 4) link_error();` failed to link at `-O0` |
| `scalarize_small_locals` | `ccfn-scalarize_small_locals`, before `ccfn-inline_calls`; small struct callees are inlined as in FTLC |
| `reciprocal_invariant_divisions` | `ccfn-reciprocal_invariant_divisions`, after vectorization |
| `merge_zero_fills` | `ccfn-merge_zero_fills`, at `-O0` |
| `infer_noreturn` | `ccfn-infer_noreturn`, at `-O1` and up; before it, `if (x) { exit(1); link_error(); }` failed to link |
| `fold_double_negations` | `ccfn-fold_double_negations`, at `-O0` |
| `form_value_tables` | `ccfn-form_value_tables`, before `ccfn-duplicate_small_joins` |
| `branch_loaded_steps` | `ccfn-branch_loaded_steps`, after `ccfn-merge_select_diamonds` |
| `branch_recurrent_selects` | `ccfn-branch_recurrent_selects`, after it; the port has no cold blocks |
| `reload_constant_loads` | `ccfn-reload_constant_loads`, before `ccfn-sink_into_arms`; only read-only and static globals, as the driver records no written globals |
| `align_fill_loops` | `ccfn-align_fill_loops`, after vectorization; a fill of a local array is left as it is |

## Missing, changes what builds (1)

| step | effect |
| --- | --- |
| `instrument_profile` | `-fprofile-generate` is not supported by the driver |

## Missing, speed only (4)

None of these can take effect until another step, not listed before, is ported.

| step | needs first |
| --- | --- |
| `collapse_nests` | `unroll_nested_constant_loops`, which FTLC runs right after it |
| `vectorize_byte_row` | `unroll_nested_constant_loops`, its only caller |
| `vector_from_lane_loads` | `vector_lane_accesses`, which makes the lane loads it joins |
| `promote_vector_buffers` | FTLC's vector runtime marks (`vec_alloc`, `__ftl_vec_free`), which the port does not emit |

`unroll_local_loops` is not ported either (see `irunroll/full.rux`).
