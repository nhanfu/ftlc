# ccfn-vectorize_loops: FTLC `vectorize_loops`

Port of part of `vectorize_loops` from FTLC 0.4.28 `src/ir/vectorize.cpp` on
`rux/irlib`, the pass `rux/ccdriver/ftlc-rux.sh` runs (x86-64, AVX2 vectors
only, no AVX-512). `rux/ccfn-vectorize/` is an older copy with only part of it.

Float and double loops are `FloatVectorizer` in `rux/irvec/vec.rux`. The
integer shapes are in `vectorize_loops.rux`.

## Element-wise loops

Handled: copy, add, sub, mul (16 and 32 bit), and, or, xor and shifts by a
constant (32 and 64 bit) over 8, 16, 32 and 64 bit lanes, with invariant
operands and overlap guards for pointer operands.  Byte and word invariants are
splatted as their 32-bit repeat, as FTLC does.

Fills of 8, 16 and 64 bit lanes go through the same form.  Sum, and, or and
xor reductions over 32 and 64 bit lanes are carried in one accumulator per
unrolled copy and folded after the vector loop.

Over 32 bit lanes, compares and selects (with absolute value, min and max
forms), signed and unsigned min and max reductions, conditional sums and counts
are handled too.

## Int counters

A `for (int i ...)` loop whose body only sign-extends `i` gets a 64-bit counter
first, so every shape here applies to it.

## Reductions and search loops

At the end of the file, for the loops the form above leaves alone:

- sums of 32-bit elements into a 64-bit accumulator;
- sums and counts over 8 and 16-bit elements, and unsigned byte sums
  (`vpsadbw`), also of `abs(a[i] - b[i])`;
- counts with unsigned compares, and counts of 64-bit elements or into a
  64-bit accumulator;
- 64-bit min and max;
- search loops (`if (a[i] == key)` or `!=`) over 16 and 32-bit elements;
- loops entered from a guard (`if (n > 0)`) instead of a preheader.

## Converting loops

One store per iteration, for what the element-wise form leaves alone:

- widening from 8, 16 or 32-bit elements, and narrowing a 32-bit value into 8
  or 16-bit elements (`vpackusdw`, `vpackuswb`; FTLC uses a byte shuffle);
- 64-bit multiply (`vpmuludq` parts);
- unsigned compares stored as 0 or 1.

A load that can meet the stored bytes keeps the loop scalar.

## Not ported

Loops with branches left in the body (masked loads and stores), unsigned
compares that feed a select, narrowing from 64-bit elements, inductions stored
as values, and FTLC's other vectorizers (16-bit dot, interleave, byte rows,
fill alignment, nest collapsing).

The output matches FTLC's shape, not its bytes: value numbers differ.

## Tests

`tests/*.c` are whole programs. Build each with `ftlc-rux.sh` at `-O1` and with
FTLC, and compare what they print.

```sh
FTLC_RUX_STRICT=1 sh rux/ccdriver/ftlc-rux.sh rux/ccfn-vectorize_loops/tests/06_search.c -O1 -o OUT
```
