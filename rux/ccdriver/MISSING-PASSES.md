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

## Nothing to port (2)

| step | why |
| --- | --- |
| `realign_locals` | folded into lowering: `ccsema/lower_func.rux` places over-aligned locals |
| `lower_target_ops` | not run on x86-64, which has all the target operations |

## Ported since (5)

| step | where |
| --- | --- |
| `drop_uncalled_functions` | `ccfn-drop_uncalled_functions`; before it, an unused static function calling an undefined one failed to link at every level |
| `fold_constant_conditions` | `ccfn-fold_constant_conditions`; before it, `if (sizeof(int) != 4) link_error();` failed to link at `-O0` |
| `scalarize_small_locals` | `ccfn-scalarize_small_locals`, before `ccfn-inline_calls`; small struct callees are inlined as in FTLC |
| `reciprocal_invariant_divisions` | `ccfn-reciprocal_invariant_divisions`, after vectorization |
| `merge_zero_fills` | `ccfn-merge_zero_fills`, at `-O0` |

## Missing, changes what builds (1)

| step | effect |
| --- | --- |
| `instrument_profile` | `-fprofile-generate` is not supported by the driver |

## Missing, speed only (12)

| area | steps |
| --- | --- |
| loops and vectors | `align_fill_loops`, `collapse_nests`, `vectorize_byte_row`, `vector_from_lane_loads`, `promote_vector_buffers` |
| branches | `branch_loaded_steps`, `branch_recurrent_selects`, `form_value_tables` |
| code and memory (`-O0` only) | `fold_double_negations` |
| code and memory | `reload_constant_loads` |
| whole program | `infer_noreturn`, `identical_functions` |

`align_fill_loops` and `collapse_nests` are also named as not ported in
`ccfn-vectorize/README.md`.
