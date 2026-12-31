# FTLC IR pass reference tool

`irpass-ref` is a standalone reference oracle for porting the IR passes of
`src/ir`.  It compiles one C/C++ source file with FTLC 0.4.28's own front end,
lowering and driver, then runs one named IR pass and prints the module text
immediately before and after it.  FTLC's pass code and `src/ir/print.cpp` are
used unchanged; only the driver's `IR::optimize` call is redirected to this
harness so that it stops at the selected pass.

The reference tree is read-only and is never modified:

```
/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base
```

The built tool is at:

```
/home/nhanjs/projects/ftlc-oc/_run/irpass-ref
```

## Build

A compile of FTLC's unity sources needs about 5.5 GB of memory; run only one
build at a time.

```sh
sh rux/ccir-ref/build.sh
# or explicitly:
sh rux/ccir-ref/build.sh /path/to/ftlc-0.4.28 /path/to/irpass-ref
```

`FTLC_SRC` and `IRPASS_OUT` can be set instead of the arguments.  The default
output path is `../../../_run/irpass-ref` relative to this directory.  The
build uses the same technique as `rux/cclex/ref`: the harness includes FTLC's
unity source list with `#define main ftlc_driver_main` and replaces
`IR::optimize`; no file under the FTLC tree is edited.

## Use

```sh
irpass-ref <pass> <source> [--before|--after|--both] [FTLC options...]
irpass-ref --list
irpass-ref --help
```

- `<pass>` is a pass name from `--list` (the nine primary names are the table
  below; individual function names are also accepted).
- `<source>` is a C or C++ source file with a `main` (FTLC's driver requires
  one, like `--emit-ir` does).
- With no output option, stdout contains two sections separated by marker
  lines:

  ```
  ===== BEFORE <pass> <source> =====
  <FTLC IR text>
  ===== AFTER <pass> <source> =====
  <FTLC IR text>
  ```

  `--before` prints only the before IR and does not run the target pass;
  `--after` prints only the after IR.  Both forms are pure IR text in the
  format `rux/ccir` reads.
- Extra arguments after the source are passed to FTLC (`-I`, `-D`,
  `-std=...`, `-f...`, `-O...`, etc.).  Options that change the driver's
  output mode (`-E`, `-c`, `-S`, `-fsyntax-only`, `-M*`, `-o`) are rejected.

Exit status: `0` success; `1` FTLC compilation/diagnostic error; `2` bad usage
or unknown pass name; `3` unsupported option or tool/environment error.  On
status `2`/`3` nothing is written to stdout.

## What "before" contains

The tool replaces `IR::optimize` and first does only representation-neutral
preparation:

1. `m.global_uses_ready = false` (the lowered function-level global-use cache
   is invalidated before any structural change).
2. For every function: `compact_ids(f)` and then `compute_rpo(f)`,
   `compute_dominators(f)`, `compute_loop_depth(f)`.

No earlier IR pass is run implicitly by the base preparation.  Some passes
need scalar allocas promoted to SSA; those passes run FTLC's own
`promote_allocas` as an explicit prerequisite **before** the before snapshot
(so the before snapshot is the SSA IR fed to the target pass).  Functions
needing `m.written_globals` run `fold_unwritten_globals(m)` as a prerequisite
before the snapshot.  The per-pass prerequisite is listed in the tables.

### IRREF_PREP: run earlier passes first

Many passes change nothing on the state above because they expect what earlier pipeline passes leave. `IRREF_PREP=a,b,c`
(names from `--list`) runs those passes, in order, before the before snapshot. `cmp.sh` passes it through. Found so far:

| Pass | IRREF_PREP that makes it change IR |
|---|---|
| `merge_equality_chains` | `canonicalize_constants` |
| `search_sorted_tables` | `local_value_numbering,simplify,simplify_cfg,form_switches,local_value_numbering,simplify,hoist_loop_invariants,eliminate_dead_code,simplify_cfg` |
| `fill_loops_as_memset` | `local_value_numbering,simplify,simplify_cfg,hoist_loop_invariants,eliminate_dead_code,simplify_cfg` (and a source that calls `memset`, `long` counter) |
| `widen_scaled_int_indexes` | `simplify` (its `Mul` by a power of two becomes the `Shl nsw` that the pass reads; `(long)(x * 4)` on `int x`) |

Before reporting that no input changes a pass, try the passes that `src/ir/pipeline.cpp` runs before its call.

The tool processes functions in `m.funcs` order, one at a time; module passes
run once.  All FTLC verification/memo modes behave as in the reference build
(they are off by default).

## Primary passes

Sizes are the exact sizes of the FTLC 0.4.28 files under the reference
`src/ir/`.  "Needs" lists prerequisites beyond the base preparation above.
The test program for each pass is `tests/<pass>.c`; stored reference snapshots
are in `tests/expected/<pass>.{before,after}.ir`.

| Pass | Source file | Size (bytes / lines) | What it needs from earlier passes | Test C program on which it changes the IR |
|---|---|---:|---|---|
| `lvn` | `src/ir/lvn.cpp` | 54,485 / 1,293 | `promote_allocas` (SSA) | `tests/lvn.c` — common subexpression `(a+b)` |
| `simplify` | `src/ir/simplify.cpp` | 150,290 / 3,131 | `promote_allocas` (SSA) | `tests/simplify.c` — `*1`, `&-1`, `|0`, `^0` |
| `branches` | `src/ir/branches.cpp` | 65,389 / 1,472 | `promote_allocas` (SSA) | `tests/branches.c` — branch dominated by `x == 0` testing `x != 0` |
| `jumpthread` | `src/ir/jumpthread.cpp` | 38,789 / 929 | `promote_allocas` (SSA) | `tests/jumpthread.c` — compare of a phi whose incoming values decide the compare |
| `switch` | `src/ir/switch.cpp` | 34,500 / 843 | `promote_allocas` (SSA) | `tests/switch.c` — eight-way equality chain formed into `Switch` |
| `ifconvert` | `src/ir/ifconvert.cpp` | 47,081 / 1,085 | `promote_allocas` (SSA) | `tests/ifconvert.c` — two pure arms and a join phi become `Select` |
| `extend` | `src/ir/extend.cpp` | 43,367 / 1,045 | `promote_allocas` (SSA) | `tests/extend.c` — `ZExt8(And(x, 255))` folded to `And` |
| `constants` | `src/ir/constants.cpp` | 95,770 / 2,163 | none (base prep only) | `tests/constants.c` — load of a never-written static global folded to `0` |
| `memory` | `src/ir/memory.cpp` | 96,537 / 2,232 | none; must see lowered allocas (SSA promotion would remove them) | `tests/memory.c` — scalar local alloca promoted by `sroa` |

The bare pass names run these FTLC functions:

| Pass | Function(s) run (over every function unless noted) |
|---|---|
| `lvn` | `local_value_numbering(m, f)` |
| `simplify` | `simplify(f, true)` |
| `branches` | `fold_dominated_branches(f, !m.null_checks, nullptr)` |
| `jumpthread` | `thread_decided_branches(f, false)` |
| `switch` | `form_switches(f)` |
| `ifconvert` | `if_convert(f, vectors_free(m, f), false, false)` |
| `extend` | `fold_extensions(f)` |
| `constants` | `fold_unwritten_globals(m)` (module pass) |
| `memory` | `sroa(f, Sroa{.small=true, .fields=true, .promote=true})` |
| `inline` | `inline_calls(m, false, nullptr)` (module pass) |
| `unroll` | `unroll_loops(f, simplify + fold_constant_branches)` |
| `unroll_jam` | `unroll_and_jam(m, f)` |
| `vectorize` | `vectorize_loops(f, isa & Avx2, m.zmm, fma_of(m.isa, f), m.optimize_size)` |
| `slp` | `slp_vectorize(m, f)` |
| `dse` | `eliminate_dead_stores(m, f)` |
| `storemerge` | `merge_constant_stores(f, nullptr)` |
| `licm` | `hoist_loop_invariants(m, f, false, nullptr)` |
| `unswitch` | `unswitch_loops(f)` |
| `mem2reg` | `promote_allocas(f)` |
| `promote` | `promote_loop_memory(m, f, false)` |
| `loadpromote` | `promote_loop_loads(f, false)` |
| `register_args` | `pass_in_registers(m)` (module pass) |
| `ranges` | `fold_ranged_checks(f)` |
| `narrow` | `narrow_floats(f)` |
| `reassoc` | `reassociate_loop_chains(f, false)` |
| `condchain` | `fold_branch_conditions(f, false)` |
| `bitloop` | `recognize_bit_loops(f)` |
| `tailrec` | `eliminate_tail_recursion(f)` |
| `exception_flag` | `fold_exception_flag(m, f)` |
| `vector_buffers` | `promote_vector_buffers(f)` |
| `widen` | `widen_sign_extensions(f)` |
| `builtins` | `lower_builtin_calls(m, f)` |
| `coroutines` | `split_coroutines(m, level)` (module pass; uses the driver's -O level) |

## Additional function-level entry points

`--list` prints the authoritative table (name, source file, prerequisite).
The other accepted names are finer-grained entry points from the same
files; they share the source file and size below.  Prerequisites are as
noted; all use base preparation first.

| Source file | Names accepted |
|---|---|
| `src/ir/lvn.cpp` | `local_value_numbering`, `propagate_equalities`, `merge_duplicate_phis`, `canonicalize_constants` |
| `src/ir/simplify.cpp` | `fold_known_compares`, `eliminate_dead_code`, `fold_constant_branches`, `simplify_cfg` |
| `src/ir/branches.cpp` | `thread_constant_branches`, `duplicate_small_joins`, `fold_dominated_branches`, `thread_phi_branches`, `split_branch_compares`, `split_branch_conjunctions`, `sink_into_arms`, `sink_increments`, `sink_single_uses`, `test_remainders_by_mask`, `merge_select_diamonds`, `fold_three_way_compares` |
| `src/ir/jumpthread.cpp` | `end_noreturn_blocks`, `infer_noreturn`, `fold_edge_decided_compares`, `thread_decided_branches`, `thread_decided_branches_copy_joins` |
| `src/ir/switch.cpp` | `form_switches`, `lower_switches`, `lower_switches_dense`, `switches_to_branches` |
| `src/ir/ifconvert.cpp` | `if_convert`, `if_convert_floats`, `if_convert_extremes`, `fold_branch_selects`, `branch_loaded_steps`, `branch_recurrent_selects`, `prefetch_tree_descents`, `prefetch_search_probes` |
| `src/ir/extend.cpp` | `fold_extensions`, `fold_load_extensions`, `narrow_low_half_arith`, `zero_extend_unread_signs`, `split_chain_sign_loads`, `drop_undemanded_extensions` |
| `src/ir/constants.cpp` | `fold_unwritten_globals`, `fold_unwritten_loads`, `vector_shift_immediates`, `fold_vector_constants`, `search_sorted_tables`, `scan_sorted_tables`, `propagate_loop_constants`, `remove_empty_counted_loops`, `evaluate_constant_loops`, `fold_counting_loops`, `count_up_loops`, `propagate_constant_arguments`, `form_value_tables`, `reload_constant_loads`, `constant_local_tables`, `resolve_local_constants` |
| `src/ir/memory.cpp` | `sroa`, `sroa_fields`, `sroa_small_fields`, `expand_small_mem_copies`, `split_copy_words`, `load_through_alloca_phis`, `phi_join_reloads`, `phi_join_reloads_loops`, `forward_stores_through_joins`, `vector_lane_accesses`, `vector_from_lane_loads` |
| `src/ir/mem2reg.cpp` (13,950 / 323) | `promote_allocas` (no prerequisite) |
| `src/ir/dse.cpp` (24,937 / 622) | `eliminate_dead_stores`, `fold_fresh_local_loads`, `drop_stores_of_loaded_values` |
| `src/ir/condchain.cpp` (11,601 / 248) | `fold_branch_conditions`, `fold_branch_conditions_one_bit`, `merge_equality_chains` |
| `src/ir/inline.cpp` | `inline_calls` (module pass) |
| `src/ir/unroll.cpp` | `unroll_loops`, `unroll_local_loops`, `unroll_nested_constant_loops`, `merge_loop_entries`, `reduce_counter_products`, `rebase_latch_counters`, `fill_loops_as_memset` |
| `src/ir/unroll_jam.cpp` | `unroll_and_jam` |
| `src/ir/vectorize.cpp` | `vectorize_loops`, `collapse_nests`, `align_fill_loops` |
| `src/ir/slp.cpp` | `slp_vectorize`, `slp_vectorize_f32x4`, `slp_vectorize_int` |
| `src/ir/storemerge.cpp` | `merge_constant_stores`, `merge_zero_stores`, `merge_narrow_stores`, `split_combined_stores`, `split_reloaded_copies`, `combine_byte_loads`, `combine_byte_stores` |
| `src/ir/licm.cpp` | `hoist_loop_invariants` |
| `src/ir/unswitch.cpp` | `unswitch_loops` |
| `src/ir/promote.cpp` | `promote_loop_memory` |
| `src/ir/loadpromote.cpp` | `promote_loop_loads` |
| `src/ir/register_args.cpp` | `pass_in_registers`, `return_in_registers` (module passes) |
| `src/ir/ranges.cpp` | `fold_ranged_checks`, `fold_loop_bound_compares`, `expand_ovf` |
| `src/ir/narrow.cpp` | `narrow_floats`, `float_phi_webs` |
| `src/ir/reassoc.cpp` | `reassociate_loop_chains`, `reassociate_by_height` |
| `src/ir/bitloop.cpp` | `recognize_bit_loops` |
| `src/ir/tailrec.cpp` | `eliminate_tail_recursion`, `return_boolean_calls` |
| `src/ir/exception_flag.cpp` | `fold_exception_flag` |
| `src/ir/vector_buffers.cpp` | `promote_vector_buffers` |
| `src/ir/widen.cpp` | `widen_sign_extensions`, `widen_counted_extensions`, `retire_narrow_counters` |
| `src/ir/builtins.cpp` | `lower_builtin_calls`, `lower_bit_builtins`, `lower_mem_builtins`, `combine_sincos` |
| `src/ir/coroutines.cpp` | `split_coroutines` (module pass, uses the driver's -O level), `forward_invariant_locals` |
| `src/ir/prepare_codegen.cpp` | `remove_trivial_phis`, `rebase_on_increment`, `count_from_start`, `disjoint_ors_as_adds`, `xors_of_ands_as_andn`, `widen_scaled_int_indexes`, `pair_divisions` (all `promote_allocas` first), `realign_locals` (no prerequisite: keeps over-aligned allocas, align > 16) |

Prerequisites among these: `search_sorted_tables`, `scan_sorted_tables`,
`form_value_tables`, and `reload_constant_loads` run `fold_unwritten_globals`
before the snapshot; all other entries generally use `promote_allocas`
(except `sroa`, `sroa_fields`, `sroa_small_fields`,
`expand_small_mem_copies`, `split_copy_words`, `fold_unwritten_globals`,
`infer_noreturn`, `promote_allocas`, the coroutine entries, which use no SSA
prerequisite, and `inline_calls`, which is a module pass on SSA).
The nine primary tests are the maintained change set; individual entries are
provided for focused tests of one function.  The other pass-file entries use
the file name and a `promote_allocas` prerequisite unless noted above; they
are exposed for reference testing and do not have stored snapshots yet.

## Full format (IRREF_FULL=1)

FTLC's `print()` hides several things that passes read.  With the environment
variable `IRREF_FULL=1` set, `irpass-ref` prints a fuller module text instead.
It applies to the default two-section output and to `--before` and `--after`
alike.  With `IRREF_FULL` unset, or set to anything other than exactly `1`,
the output is FTLC's `print()` unchanged, byte for byte.

The full text is a superset in the same line style, so a reader of the plain
format needs only small additions.  The harness writes it itself
(`irref_print` in `irpass_ref.cpp`); no FTLC file is changed.

### Lines

- Before the first `func`, `;` lines hold module facts.  A reader that already
  skips `;` lines needs no change.

  ```
  ; irref-full 1
  ; module main=NAME optimize_size=0|1 null_checks=0|1 lazy_guards=0|1 coroutines=0|1 gnu_vectors=0|1 reactor=0|1 global_uses_ready=0|1 exc_flag=N isa=0xHEX avx2=0|1 zmm=0|1 popcnt=0|1 fma=0|1 avx512=0|1 max_memory=N
  ; global N name=S size=S align=A zero=0|1 tls=0|1 lazy_guard=0|1 readonly=0|1 written=0|1|? taken=0|1|?
  ; data N size=S hex=HEX           (only for a global with data bytes)
  ; reloc global=N offset=O to=gG|strS addend=A
  ; string N used=0|1|? len=L hex=HEX
  ```

  `written` is `m.written_globals[N]` and `taken` is
  `m.address_taken_globals[N]`.  `?` means the vector is shorter than the
  global list (`fold_unwritten_globals` has not run yet).  `to=gG` names a
  global index, `to=strS` a string index.  A `GlobalAddr #N` instruction uses
  the same N as the `global N` line.

- A `func` line is as before, with a trailing comment group after `{`:

  ```
  func NAME(i32, i64) -> i32 {  ; next_id=N attrs=0xHEX ...
  ```

- A block line is `bN:`, then the predecessor group `  ; preds b1 b2` (as
  before), then a block group `  ; key=value ...` when any block key is set.

- An instruction line is as before.  Constants are now lines too.  Each
  instruction may end with one group `  ; key=value ...`.

- Trailing comment groups start with two spaces and `;`.  Inside a group, keys
  are separated by single spaces.  A group may be followed by another group on
  the same line (the block line with preds).

- Constants:

  ```
  %7:i64 = Const #5
  %8:f64 = FConst #0.5            (printed with %.17g)
  %9:i64 = Add 5@%7, %3
  ```

  An operand that is a constant is written `value@%id`: `5@%7` above, or
  `%.17g@%id` for an `FConst`.  Any other operand is `%id`, as before.  In the
  full format a constant operand is never a bare number.

- `#imm` follows the opcode, as before.  It is always printed for `Arg`,
  `Alloca`, `GlobalAddr`, `StrAddr`, `MemCopy`, `VConst`, `FRound` and `Ovf`.
  For other opcodes it is printed only when non-zero.  It is not printed for
  `Call` (the union holds the callee), `Switch` (the table index is `table=`),
  `VOp` and `VMem` (their `[hex]` form is unchanged), `Const` and `FConst`.

### Keys

"Default" is the value that makes the key absent.  "always" means the key is
printed on every line of that kind.

Function group (on the `func` line):

| Key | Default | Meaning |
|---|---|---|
| `next_id` | always | `Function::next_id` |
| `attrs` | 0 | `Function::attrs` as hex, bits as in the table below |
| `writes_other` | 1 | printed as `0` when the function may write memory it does not name |
| `written_params` | `~0` | bitmask of parameters written, as hex |
| `no_capture`, `restrict_params` | empty | per-parameter byte lists `[0,1,...]` |
| `deref_params` | empty | per-parameter `u32` list |
| `reg_ret`, `ret_bool` | 0 | flags |
| `sret_size`, `late_size`, `decl_line` | 0 | numbers |
| `ret_align` | 1 | return alignment |
| `align` | 0 | function alignment |
| `grows`, `may_rem`, `may_div`, `reachable`, `is_runtime`, `c_runtime`, `fnptr_thunk`, `fnptr_unchecked`, `undefined`, `undefined_called`, `user_body`, `stack_vectors`, `declared_inline`, `in_class`, `tmpl_inst`, `always_inline`, `raises_isa`, `byte_loop`, `o0_vector`, `calls_setjmp`, `never_entered`, `weak_inline`, `exc_entry_clear`, `keeps_exc_flag`, `exc_always`, `loops`, `constant_p`, `naked_asm`, `cross_valid`, `vec_alloc`, `calls_vec_alloc`, `profiled`, `has_call_hi`, `avx512_target`, `no_popcnt` | 0 | flags, printed as `1` |
| `float_selects` | 1 | printed as `0` when false |
| `allocator`, `dispatch_arg` | -1 | numbers |
| `dispatch_targets` | 0 | number |
| `byval_plan` | -1 | number |
| `ret_pieces` | empty | list `offset:mem:sign` (`mem` is the type number, the order of `Ty`) |
| `arg_pieces` | empty | list `param:align:offset:mem:sign` |
| `inline_id` | `~0` | number |
| `lowered_scan` | 0 | number |
| `target_isa`, `low_isa`, `asm_impossible_at` | 0 | hex |
| `global_escaped`, `global_taken_in` | empty | lists of global indices (`GlobalUses::escaped`, `taken_in`) |
| `global_loads` | empty | list `bN:%id` of `GlobalUses::loads` |
| `lowered_callees`, `fnptr_table` | empty | lists of callee names |
| `cross_users` | empty | list `%id` |
| `local_const_globals` | empty | list of global indices |
| `local_consts` | 0 | number of `local_consts` entries |

Block group:

| Key | Default | Meaning |
|---|---|---|
| `cold`, `hint_cold`, `dispatch`, `vector_loop`, `in_handler` | 0 | flags, printed as `1` |
| `count` | 0 | `Block::count` |
| `rpo` | -1 | `Block::rpo` |
| `loop_depth` | 0 | `Block::loop_depth` |
| `freq`, `loop_freq`, `branch_w` | 0 | `Block` float fields, `%.9g` |
| `idom` | none | `bN` of the immediate dominator |
| `dom` | absent | `PRE-POST` dominator numbering, printed when `dom_pre >= 0` |

Instruction group:

| Key | Default | Meaning |
|---|---|---|
| `callee_attrs` | always (on `Call`) | callee `attrs`, hex |
| `callee_writes_other` | 1 | printed as `0` when the callee may write other memory |
| `callee_written_params` | `~0` | callee bitmask, hex |
| `callee_ret` | always (on `Call`) | callee return type |
| `callee_reg_ret`, `callee_grows`, `callee_is_runtime`, `callee_undefined`, `callee_reachable` | 0 | flags |
| `table` | always (on `Switch`) | index into `Function::switches` |
| `in_range` | 0 | `SwitchTable::in_range` |
| `weights` | absent | the `SwitchTable::weights` floats, one per successor, from `switch_weights`.  Printed only when `weights != ~0` |
| `mem` | none | `Inst::mem` for ops other than `Load`/`Store` (those print it in the opcode) |
| `mem_signed` | 0 | `Inst::mem_signed` for ops other than `Load` |
| `dead`, `nsw`, `inbounds`, `unpredictable`, `extent`, `crossing`, `int_addr`, `call_copy`, `fresh`, `lifetime`, `boolean` | 0 | `Inst` flags, printed as `1` |
| `spare` | 0 | the two-bit `Inst::spare` field, printed as `1` |
| `align` | 1 | `Inst::align()` in bytes (from `align_log`) |

`Ovf` immediate: `#imm` is the flag word: bits 0-1 are the operation (0 add,
1 sub, 2 mul), bit 2 (value 4) is unsigned.

Attribute bits for `attrs` (`FnAttr` in `support/common.h`):

```
NoInline 1, Cold 2, Hot 4, Pure 8, Const 16, NoDiscard 32, Weak 64,
AlwaysInline 128, NoReturn 256, Deprecated 512, GnuInline 1024, Internal 2048,
Naked 4096, Avx512 8192, NoPopcnt 16384, RaisesIsa 32768
```

`pure_call` (in `ir/util.h`) tests `Pure | Const`.  `licm.cpp` (line 454) and
`lvn.cpp` (line 1062) test `Const` on their own.

Not printed: epoch counters (`cfg_epoch`, `ir_epoch`, `rpo_epoch` and the
rest), `Function::lines` and `debug_vars` (debug information), `dom_children`, `Module::const_pool`,
`host_imports`, `host_exports`, `fn_ids`.  These are not read by the passes
in the table below.

### Which pass needs which field

These are the files that read each field (checked against the FTLC 0.4.28
sources under `src/ir/`).  A port of one of these passes needs the field
listed for it.

| Field or fact | Printed as | Read by |
|---|---|---|
| Const/FConst ids, types, block positions; `N@%id` operands | Const/FConst lines | Any port that counts constants or tells two equal constants apart (passes count them; the plain format hides them) |
| `Ovf` operation and unsigned flag | `Ovf #imm` | `ranges.cpp` (`fold_ranged_checks`, `expand_ovf`), `branches.cpp` (Ovf placement), `simplify.cpp` (line ~1635) |
| Callee `attrs` (`Pure`, `Const`) | `callee_attrs` on `Call`, `attrs` on `func` | `util.h` (`pure_call`), `lvn.cpp` (`Const`), `licm.cpp` |
| Callee `writes_other`, `written_params`, `reg_ret`, `grows` | `callee_*` on `Call`, function group | `util.h` (`readonly_call`, `grows_call`), `alias.cpp`, `inline.cpp`, `register_args.cpp`, `loadpromote.cpp` |
| `written_globals`, `address_taken_globals` | `written=`, `taken=` on `global` lines | `constants.cpp` (`fold_unwritten_globals`, `fold_unwritten_loads`, sorted-table folds), `alias.cpp` (address-taken check, used by DSE's alias queries) |
| Global data relocations | `reloc` lines, `data` lines | `constants.cpp` (refuses relocated globals), `lower.cpp` |
| `GlobalUses` lists | `global_escaped`, `global_taken_in`, `global_loads` | `constants.cpp` (lines 441-491), `coroutines.cpp` |
| `lifetime` | `lifetime` on `Inst` | `dse.cpp` (lines 89, 244, 276, 330), `mem2reg.cpp`, `memory.cpp`, `storemerge.cpp`, `constants.cpp` |
| `mem_signed` on non-Load | `mem_signed` | `dse.cpp` (line 361, sign extension of stored bits) |
| `nsw` | `nsw` | `simplify.cpp`, `lvn.cpp`, `extend.cpp`, `widen.cpp`, `unroll.cpp`, `vectorize.cpp`, `slp.cpp`, `constants.cpp`, `branches.cpp` |
| `int_addr` | `int_addr` | `alias.cpp`, `lvn.cpp`, `reassoc.cpp`, `simplify.cpp`, `vectorize.cpp`, `licm.cpp`, `ifconvert.cpp` |
| `inbounds`, `extent` | `inbounds`, `extent` | `memory.cpp`, `branches.cpp`, `licm.cpp`, `ifconvert.cpp` (`inbounds`); `memory.cpp` (`extent`) |
| `crossing` | `crossing` | `extend.cpp`, `pipeline.cpp` |
| `unpredictable` | `unpredictable` | `ifconvert.cpp` |
| `boolean` | `boolean` | `simplify.cpp` (`is_boolean`), `extend.cpp`, `vectorize.cpp`, `constants.cpp`, `ifconvert.cpp`, `memory.cpp` |
| `fresh` | `fresh` | `alias.cpp`, `inline.cpp` |
| `call_copy` | `call_copy` | `lower.cpp` |
| `align_log` | `align=` | `ifconvert.cpp` |
| Switch `weights`, `in_range` | `weights=`, `in_range` on `Switch` | `cfg.cpp` (block frequencies from switch weights), `simplify.cpp`, `pipeline.cpp`, `inline.cpp` |
| Parameter attributes `no_capture`, `restrict_params`, `deref_params` | function group | `alias.cpp`, `register_args.cpp`, `licm.cpp`, `vectorize.cpp` |
| Block `cold`, `hint_cold`, `in_handler`, `dispatch` | block group | `branches.cpp`, `cfg.cpp`, `unswitch.cpp`, `inline.cpp`, `switch.cpp` |
| Block `vector_loop` | block group | `vectorize.cpp` |
| Block `count`, `freq`, `loop_freq`, `branch_w` | block group | `cfg.cpp` and the passes that use profile counts |
| Dominator facts (`idom`, `dom`) | block group | `cfg.cpp` and most passes that call `compute_dominators` |

## Check

```sh
export RUL_LANG=/home/nhanjs/projects/rul-wt/develop-merge   # optional: enables ccir roundtrip
sh rux/ccir-ref/check.sh
# or: sh rux/ccir-ref/check.sh /path/to/irpass-ref
```

`check.sh` runs each primary pass on its test source, compares both pure
`--before` and `--after` outputs byte for byte with `tests/expected/`, checks
that the IR changed, checks the default two-section output splits back to the
same before/after IR, checks rejection statuses (`2` unknown pass, `3`
unsupported option, `2` missing arguments), and, when `RUL_LANG` is set,
rebuilds `rux/ccir/ccir.rux` and verifies every before/after snapshot reads
and reprints byte for byte through `ccir`.

Measured with the checked-in binary (FTLC 0.4.28 reference):

```
ccir-ref: 9 stored before, 9 stored after, 9 changed, 9 default split, 3 rejected, 18 ccir roundtrips, 0 failed
```
