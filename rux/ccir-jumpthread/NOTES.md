# ccir-jumpthread

`ccir-jumpthread.rux` is `rux/ccir/ccir.rux` plus the part of FTLC 0.4.28
`src/ir/jumpthread.cpp` that can be evaluated from the printed IR text.  It reads
the `--emit-ir` text, runs the pass on each function, and prints the text again.

## Ported

- `decision_op` and the small integer/compare helpers (`eval_compare`,
  `mirrored_compare`, `inverted_compare`, `compare_interval`, `RangeMeet`,
  `implied_by_range`, `same_value`).
- `masked_test`, `known_on_edges`, `masked_test_above`, `masked_decided` (the
  latter is present but not reached, because `copy_joins` is off).
- `value_on_edge` (constants, phis, selects, zext/sext/trunc/not, and/or/xor,
  compares, edge-decided compares, and `held_on_entry`).
- `fold_edge_decided_compares` with `joins == nullptr`: a compare of a phi at a
  join whose value is the same on every predecessor edge becomes `Const`.
- The decided-edge part of `thread_decided_branches` on `CondBr` decision
  blocks: if an edge is decided, the predecessor is redirected to the decided
  successor, its phi operand is forwarded, the old predecessor is removed from
  the decision block, and the decision block's phis lose that operand.
- The same-constant condition fold in the main loop of
  `thread_decided_branches` (`become_const` when all preds decide the same
  value).
- `thread_whole` for partial threading (with computed dominators, dominated-use
  rewriting, `keep_preds`, and `rehome`).  A whole-block thread (which needs
  unreachable-block removal) and a use that needs a new phi instruction exit
  with status 3, because new instruction ids are not in the text.

Constants omitted by `print.cpp` are represented as synthetic `Const`/`FConst`
values.  Their type is inferred from the using instruction and operand
position.  Integer operands keep their text span; a compare changed to `Const`
makes its users print the immediate value, as `print_operand` does for a `Const`
instruction.

## Not ported, and why

The IR text does not contain the information below; the pass does not guess.

- `end_noreturn_blocks` and `infer_noreturn`: need `Function::attrs`
  (`NoReturn`, `Pure`, ...), `is_runtime`, `never_entered`, and callee pointers.
  The text prints only a callee name.  These functions are not run.
- `copy_joins_into_deciding_preds`: needs cloning instructions and assigning new
  identifiers.  The text omits identifiers of all `Const`, `FConst`, `Store`,
  `CondBr`, `Br`, `Switch`, `Ret`, `Unreachable` and void-`Call` instructions,
  so FTLC's `next_id` for new instructions is not in the text.  It also needs a
  precise list of hidden `Const` instructions in each block for its size/use
  limits.  This part is not run.
- Sinking of decision work into successors (`sunk`): same missing `next_id` and
  hidden-constant block contents.
- Whole-block `thread_whole` removal (`remove_unreachable`), a
  `thread_whole` use needing a new phi, `forwardable_phi_edge`, `Switch`
  decision blocks and `pinned_on_edge`: not ported (whole/new-phi cases exit
  3).  An edge whose removal would leave the decision block with no
  predecessor is left unthreaded, so no block is orphaned.
- New instructions are never created, so the missing hidden ids never have to
  be guessed.

The text format itself is still checked by the original `ccir` parser; a
reference to an instruction id that is not printed, or a malformed token, ends
with status 3.  Arena exhaustion ends with status 4.

## Small C programs where the pass should change the IR

The following patterns make a decision block's condition known on an incoming
edge (the first two fold a compare or thread an edge after mem2reg at `-O1`/`-O3`):

```c
int redundant_compare(int x) {
    int r = 0;
    if (x == 5) {
        if (x == 5)
            r = 1;
    }
    return r;
}
```

```c
int decide_after_branch(int x) {
    int y;
    if (x & 1)
        y = x;
    else
        y = x + 2;
    if (x & 1)
        return y;
    return y - 1;
}
```

```c
int phi_decided(int c, int a, int b) {
    int v = c ? a : b;
    if (v == a && c)
        return 1;
    return 0;
}
```

With `-O0` the explicit loads/stores usually hide the decision; to see the
change most directly, run the pass on an IR text whose `CondBr` condition is a
`Phi` or a compare whose operands are decided on the predecessor edge, for
example a function containing:

```text
func f(i32) -> i32 {
b0:  ; preds b0 b2
  ...
  %1:i32 = Phi [b0: 0], [b2: 1]
  %2:i32 = Eq %1, 0
  CondBr %2, b1, b2
}
```

On such an input the printed compare becomes `0`/`1` (or the predicate on the
edge is forwarded and the unreachable edge is removed from the join's phis).
