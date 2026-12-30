# expand_ovf

`expand_ovf.rux` reads the IR text printed by FTLC `--emit-ir`-style printing (`irpass-ref expand_ovf FILE.c --before`),
runs `expand_ovf` from `src/ir/ranges.cpp` (FTLC 0.4.28) and prints the result in the same format. Reader and printer are
those of `rux/ccir/ccir.rux`.

## What the pass does

For each `Ovf` instruction (the overflow test of a checked integer operation) it inserts the arithmetic before the Ovf and
turns the Ovf into the test:

- i32 operands: both widened with `SExt`, the 64-bit op, then `Or(Sgt(w, INT32_MAX), Slt(w, INT32_MIN))`.
- i64 multiply: `Mul`, `MulHS`, `Sar(lo, 63)`, then `Ne(hi, sar)`.
- i64 add/sub: `r = op(x, y)`, `p`, `q` as xors, `And(p, q)`, then `Slt(a, 0)`.

Inserted instructions get fresh ids above the largest id of the function. Blocks get a new instruction range at the tail
of the instruction arena; operands naming other instructions keep their value ids.

## The kind of an Ovf is not in the text

`print.cpp` does not print the immediate of `Ovf`, which holds the kind (add, sub, mul) and the unsigned flag. The port
reads the kind from the sanitizer check that FTLC emits for a checked signed operation: the block the `CondBr` on the Ovf
goes to (its only predecessor is the block with the CondBr) calls `__ftl_ubsan`, and the first argument is
`UbKind | flags`, with `0x200` for unsigned. Kinds 0, 1, 2 map to add, sub, mul.

An Ovf without such a check (for example from `__builtin_add_overflow` and the other `__builtin_*_overflow` forms) has no
printed kind, so the port exits 3 on it. Nothing is guessed.

Operands that are constants (`Const` instructions print as numbers) are accepted only where their type is not needed;
an Ovf whose first operand is a constant also exits 3, because its type is not printed.

## Checks

- `tests/ovf_*.c`: five builtin-overflow programs. Each one changes under `expand_ovf` (1 to 2 Ovf instructions in the
  reference). All five exit 3 in the port, so `cmp.sh` reports them as unsupported.
- `tests/sanitize/*.c`: signed add, sub and mul for i32 and i64, and one module with four checked Ovf. They need
  `-fsanitize=signed-integer-overflow`, which `cmp.sh` does not pass. Compared with the flag, the port output equals the
  reference `--after` text after renumbering (`renum.awk`) for all seven files.

Build: `TMPDIR=... ruxc rux/ccfn-expand_ovf/expand_ovf.rux OUT` (the proof kernel accepts the program).
