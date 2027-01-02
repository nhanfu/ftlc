# ccfn-reciprocal_invariant_divisions

FTLC 0.4.28's `reciprocal_invariant_divisions` (`src/ir/constants.cpp`): in a
loop, a 32-bit division or remainder by a value the loop does not change is
done with a reciprocal computed once before the loop.

The driver runs it after vectorization and before unrolling, as FTLC does,
followed by `simplify` and dead code elimination.

`irpass-ref` cannot run this pass, so there is no differential test of the IR.
`tests/01_all_signs.c` (also `ccdriver/tests/624_invariant_divisors.c`)
compares program output with FTLC for every operator, including `INT_MIN`,
negative divisors and a constant dividend.

Differences from FTLC: blocks are not marked cold, so cold loops are rewritten
too; the mask for a divisor of 1 is always built (dead code elimination removes
it); divisions of a loop are taken in block order.
