# ccfn-fold_constant_conditions

What FTLC 0.4.28 does to constant branches: `fold_constant_conditions`
(`src/ir/pipeline.cpp`), `fold_constant_branches` (`src/ir/simplify.cpp`) and
the code generator dropping unreachable blocks. A branch on a comparison of two
constants, or a switch on a constant, becomes a jump, and the blocks nothing
reaches go, with their `; preds` entries and Phi operands. Without it, dead
code that calls something never defined fails to link.

It is a text filter over the plain-format IR. `rux/ccdriver/ftlc-rux.sh` runs
it on `raw.ir` at every level, before `drop_uncalled_functions`, so that a
static function called only from dead code is dropped too.

Differences from FTLC:

- It runs at every level, not only `-O0`: the later passes leave some constant
  switches with negative cases (see `ccdriver/PASS-BUGS.md`).
- At `-O0` it accepts more than FTLC, which keeps a constant switch with case
  ranges, or `while (0)`, and then reports the undefined function.
- Case values print as unsigned numbers of the switch's own width, which the
  plain format does not name. A negative operand is taken as 32 bits unless
  some case needs 64.

Test: `rux/ccdriver/tests/623_constant_conditions.c`. There is no `irpass-ref`
comparison: this stands in for steps spread over lowering and code generation.
