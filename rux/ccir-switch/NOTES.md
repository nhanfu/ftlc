# ccir-switch

`ccir-switch.rux` is `rux/ccir/ccir.rux` with FTLC's switch lowering pass
(`src/ir/switch.cpp`: `lower_switches`, `lower_switch`, `SwitchLowering::dispatch`,
`bit_test`, `same_successor`, `phis_agree`, `same_value`, and the `remove_unreachable`
work of `src/ir/cfg.cpp`) inserted between parsing the IR text and printing it.

For every function whose block terminator is a `Switch`, the program rebuilds the
function in a per-function working CFG, runs `lower_switches(f, false)` (all switches
are lowered to comparison trees and bit tests), removes unreachable blocks, renumbers
blocks, and prints that function. Every other function is printed from the parser's
arrays exactly as `ccir` prints it.

## Ported

- Parsing and printing of the `--emit-ir` text, including switch tables, Phi operands,
  numeric operands, and the byte-exact number/name spans.
- `lower_switches(f, keep_dense = false)` and `lower_switch`:
  - `SwitchLowering::dispatch` table-like/bit-test decision and default-like filtering;
  - the minimum/range dispatch, binary split, linear comparison, and bit-test lowering;
  - new block creation, predecessor/successor updates, Phi operand removal and reinsertion
    when edges are rewritten, and reuse of `same_successor`/`phis_agree`/`same_value`;
  - `remove_unreachable` / block renumbering after lowering.
- Pred/Phi operand order, block numbering for newly created blocks, constant wrapping for
  `i32` vs `i64` switch values, and unsigned 64-bit comparisons on signed bit patterns.

## Not ported / limits

- `form_switches` and its `SwitchFormer` helpers (`dispatch_target`, `value_bound`,
  `small_region`, `rewrite`) are not run. `form_switches` is a code-generation pass and
  needs function metadata that the IR text does not contain (`is_runtime`, `user_body`,
  `in_handler`, callee attributes, loop-depth/profile facts). The pass implemented here is
  the IR lowering pass.
- `dense_switch`, `switch_tree_size`, `switch_value`, `switch_succ`, and
  `switches_to_branches` are not invoked. The lowering mode is `keep_dense = false`; the
  emitted IR therefore has no `Switch` terminators left, independent of
  `target_has_jump_tables`.
- The IR text does not print `next_id`, nor the IDs of `Const`/`FConst` instructions or of
  result-less instructions (`Br`, `Ret`, `Store`, `Switch`, ...). New instructions are
  therefore numbered starting at one past the largest printed instruction id in the
  function. This preserves valid unique IDs but cannot reproduce FTLC's internal gaps
  from unprinted constants/result-less instructions.
- A `Switch` whose operand is a numeric literal (a skipped `Const`/`FConst`) has no
  printable operand type; the pass exits with status 3 instead of guessing its type.
  Comparing two float-typed numeric operands in `same_successor` likewise has no constant
  identity in the text and exits with status 3. Normal switches on SSA values lower.
- Switch weights, source line numbers, verification-only flags, and target jump-table
  decisions are not in the IR text and are not reconstructed.

## C programs that should change IR

1. Dense switch (kept as `Switch` in FTLC's `--emit-ir -O3` on x86, because
   `target_has_jump_tables && dense_switch`; this pass lowers it to branches/bit tests):

```c
volatile int sink;
void f(int x) {
  switch (x) {
    case 0: sink = 10; break;
    case 1: sink = 11; break;
    case 2: sink = 12; break;
    case 3: sink = 13; break;
    case 4: sink = 14; break;
    case 5: sink = 15; break;
    case 6: sink = 16; break;
    case 7: sink = 17; break;
    default: sink = -1; break;
  }
}
```

2. A hand-written IR input with a `Switch` terminator, for example the form in
   `rux/ccir/tests/syntax/01_switch.ir` (`Switch %0, default b2, ...`), is lowered to
   `Eq`/`Ult`/`Uge` comparison branches and unreachable target blocks are removed. A
   case range wider than 64 values can additionally produce the bit-test sequence
   (`Sub`, `ZExt`, `Select`, `Shr`, `And`, `Ne`).

3. A function with a dense switch over a small unsigned range whose cases share targets
   can exercise the `bit_test` popcount path and the `like_dflt` filtering of default-like
   case targets.
