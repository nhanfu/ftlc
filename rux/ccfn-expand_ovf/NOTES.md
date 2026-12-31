# expand_ovf

`expand_ovf.rux` reads FTLC's IR in the full format (`IRREF_FULL=1`, see `rux/ccir-ref/README.md`), runs `expand_ovf`
from `src/ir/ranges.cpp` (FTLC 0.4.28) and prints the result in the plain format of `IR::print`. The reader is that of
`rux/ccfull/ccfull.rux` (copied here); the pass is added after it.

## What the pass does

For each `Ovf` (the overflow test of a checked integer operation) it inserts the arithmetic before the Ovf and turns the
Ovf into the test. The Ovf keeps its id and its type.

- i32 operands: both widened (`SExt`, or `ZExt` when unsigned), the 64-bit op, then for signed
  `Or(Sgt(w, INT32_MAX), Slt(w, INT32_MIN))`, for unsigned `Ugt(w, 0xffffffff)`.
- i64 unsigned: `Ult(Add(x, y), x)`, or `Ult(x, y)` for sub.
- i64 signed multiply: `Mul`, `MulHS`, `Sar(lo, 63)`, then `Ne(hi, sar)`.
- i64 signed add/sub: `r = op(x, y)`, `p`, `q` as xors, `Slt(And(p, q), 0)`.

## The kind of an Ovf is a fact

The kind (add, sub, mul) and the unsigned flag are in the Ovf's `#imm` (`IN_IMM`: bits 0-1 the op, bit 2 unsigned). The
plain text does not print it, so the program exits 3 unless the input has the full-format header (`; irref-full 1`).
Nothing is guessed from the plain text.

## Shapes that exit 3

An Ovf without two operands; an operand whose defining instruction is not in the function; a kind of 3.

## Representation

Blocks that hold an Ovf are copied to the tail of `insts`, with the expansion in place, and get the new range. Operands
are copied as they are (a constant operand stays a number); constants the pass makes are `K_IMM` operands.

## Checks

- `tests/ovf_*.c` (five builtin-overflow programs) and `tests/ovf_uns.c` (unsigned builtin add, sub, mul in 32 and 64
  bits). `cmp.sh` with `FULL=1`: all six change under FTLC and match the reference after renumbering.
- `tests/sanitize/*.c` (signed add, sub, mul, i32 and i64, plus a mixed module): `check.sh PORT IRPASS_REF` reads the full
  format and compares with the reference after-text. All seven match.

- `tests/st_*.c` (14 stress programs): checked add, sub, mul in 8, 16, 32, 64 bits, signed and unsigned; an unused result;
  constant operands; a loop-carried phi operand; equal operands; a mix of kinds; the flag consumed by a branch and by a
  select. Each changes under FTLC (plain or `-fsanitize=signed-integer-overflow`). All match the reference, with no
  exit 3. Some match only after renumbering: FTLC allocates an id for an intermediate constant that the port keeps as a
  `K_IMM` operand, so the new value numbers differ.

A reader bug found on the way and fixed in this copy (not in `rux/ccfull`): a key with an empty value (`hex=`, which FTLC
prints for a string or global with no bytes) was refused, so any module with an empty string failed with exit 3.

Build: `TMPDIR=... ruxc rux/ccfn-expand_ovf/expand_ovf.rux OUT`.
