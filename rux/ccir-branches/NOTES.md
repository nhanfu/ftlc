# Branch passes from FTLC `src/ir/branches.cpp` in Rux

`ccir-branches.rux` reads the IR text printed by FTLC `--emit-ir` (same parser as `rux/ccir/ccir.rux`),
runs the ported branch passes on a mutable copy of the IR, and prints the result in the same text format.
The reference is FTLC 0.4.28.

## Ported

The following functions of `src/ir/branches.cpp` are ported, with the same conditions on operands,
block counts and CFG shape:

- `test_remainders_by_mask` (`SRem` by a power of two whose only uses are zero tests becomes `And`).
- `fold_three_way_compares` (`(a < b) - (a > b)` and `(a > b) - (a < b)` compare folding, including the
  Phi case; new compares and Phis are inserted at the same positions).
- `thread_phi_branches` (a two-instruction block `Phi; CondBr` threads predecessor `Br` edges directly to
  the true/false successors). Unreachable blocks left by the threading are removed and blocks renumbered.
- `split_branch_compares` and `split_branch_conjunctions` (compares used by branches are cloned to the branch,
  and `And`/`Or` branch conditions are split into two blocks, updating successor preds and Phi operands).
- `fold_trunc_phis_and_unit_compares` (called by `sink_increments`)
- `sink_increments` and `sink_to_successor`
- `sink_single_uses`

Support code ported from the headers it uses: `same_value`, `mirrored_compare`, `inverted_compare`,
`eval_compare`, `is_boolean` (without the hidden `Load.boolean` flag), `known_umax`, `is_pure`,
`has_side_effects`, `Range`-free parts of `util.h`, `IRBuilder` constant/compare creation and placement,
`DCE` from `simplify.cpp`, RPO, dominators, loop depth and unreachable-block removal from `cfg.cpp`.
The passes run per function in the order: remainder mask, three-way compares, thread phi branches, split
branch compares, split branch conjunctions, sink increments (including its fold-trunc and successor sinking),
sink single uses.

## Not ported or limited

Not ported:

- `thread_constant_branches`: needs `value_on_edge` (from `jumpthread.cpp`), instruction cloning for a whole
  block chain, `Alloca` repair slots and `promote_allocas`.
- `duplicate_small_joins`: needs block/region cloning, `fold_int_binary`, and block cold/hint flags.
- `fold_dominated_branches`: needs `fold_edge_decided_compares` and facts not printed in `--emit-ir` text:
  `nsw`, `inbounds`, block `cold`/`hint_cold`, `sanitize.checks`, `__ftl_ubsan` check classification, and
  function-pointer identity for `accessed_base`. Running it from text alone would require guessing these
  flags, so it is not run.
- `merge_select_diamonds` and `sink_into_arms`: not ported in this version.

Limitations in the ported part (all conservative; no transformation is invented):

- The text does not print `Inst::boolean` on `Load.i8` (used by `is_boolean` in `split_branch_conjunctions`).
  Such a load is treated as not boolean, so that conjunction split is skipped rather than guessed.
- The text does not print `Const` instructions. Parsed integer constants are kept as numeric spans and their
  type is unknown (`-1`); `known_umax` returns the full type bound for them instead of guessing a width.
  Newly created constants consume an instruction id like `IRBuilder.entry_const`/`constant`, and are printed
  inline as numbers.
- Hidden `Const` instruction ids in the input are not recoverable from the text. `next_id` is taken as
  `max printed id + 1`, so newly created instruction ids match FTLC when no trailing unused constant had a
  larger id.
- `Call` function attributes (`Pure`/`Const`) are not printed, so `eliminate_dead_code` keeps all calls as
  if they had side effects.
- `simplify_cfg` after `thread_phi_branches` is approximated by removing unreachable empty blocks and
  renumbering; other block sharpening is not done.
- `sink_increments`/`fold_trunc...` use the printed type of instructions; a constant operand has no printed
  type in the text.

When the input is not valid text for the printer grammar, or a predecessor/target block id cannot be resolved,
the program exits with status 3 and writes no output. Arena overflow exits with status 4.

## Small C programs where the pass should change the IR

These are small source shapes; the transformation happens on the IR forms shown (a C compiler at `-O0`
or an IR input with the listed pattern is needed if the `-O3` pipeline already removed it).

1. `test_remainders_by_mask`
   ```c
   int is_mult8(int x) { return x % 8 == 0; }
   ```
   IR: `%r = SRem %x, 8; %c = Eq %r, 0` becomes `%r = And %x, 7; %c = Eq %r, 0`.

2. `fold_three_way_compares`
   ```c
   int sign(int a, int b) { return (a < b) - (a > b); }
   ```
   IR: `Sub (Slt a b), (Slt b a)` consumed by a compare folds to `Eq`/`Sle`/`Sge`/etc. on `a, b`.

3. `split_branch_compares` and `split_branch_conjunctions`
   ```c
   int both(int a, int b) { if (a < 10 && b > 20) return 1; return 0; }
   ```
   IR with `%c = And (Slt %a,10), (Sgt %b,20); CondBr %c, bT, bF` splits into a compare branch
   followed by the second compare branch and duplicates Phi operands at the join.

4. `thread_phi_branches`
   ```c
   int phi_branch(int x) { int t = x; if (t) return 1; return 0; }
   ```
   IR where a block is exactly `%p = Phi [...]; CondBr %p, b1, b0` and its predecessors are `Br` into it:
   predecessor `Br` edges become `CondBr` on the respective Phi operand directly to `b1`/`b0`.

5. `sink_increments` (includes `fold_trunc_phis_and_unit_compares` and `sink_to_successor`)
   ```c
   int sum(int *a, int n) { int s = 0; for (int i = 0; i < n; i++) s += a[i]; return s; }
   ```
   IR with `%i = Add %i, 1` in a loop and `%t = Trunc %i; Slt %t, %n` or an Add/Sub `+1` compare:
   the unit compare is rewritten to `Slt`/`Sle` and the increment is moved down to its last use.
   Also a unit-only Phi of `Trunc i64` phis is widened to an `i64` Phi followed by `Trunc`.

6. `sink_single_uses`
   ```c
   int f(int a, int b) { int x = a * b; return x + 1; }
   ```
   IR with a single-use movable instruction (`Add/Sub/Mul/And/Or/Xor/Shl/Sar/Shr/Rotl/Neg/Not/SExt/ZExt/Trunc/...`)
   separated from its only user in the same block: the instruction is moved just before the user.
