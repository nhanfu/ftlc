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

## Counters, addresses and directions

`int` counters of floating loops are widened before the floating vectorizer runs,
and a constant stored to a `float` or `double` element is taken however it is
written (`d[i] = 0`).

Before matching, as FTLC does:

- a second pointer or counter becomes `start + (counter << s)`;
- a test `i + c <= n` becomes `next < bound`;
- an invariant offset in an address (`b[i + 1]`, `b[i + off]`,
  `b[r * 8 + i]`) moves into the base computed before the loop.

The element-wise form also takes:

- arrays walked downwards, alone or against a forward walk (`vpermd` when the
  directions differ, 32 and 64 bit lanes);
- the counter truncated to `int` as a lane value;
- unsigned compares that feed a select;
- unsigned saturating add and subtract of 8 and 16-bit elements.

The reductions also take conditional sums into 64 bits and dot products of
signed 16-bit elements.

## Branches in the body

An `if`, with or without `else`, around loads and stores of 32 or 64 bit
elements: the arms' loads and stores become AVX2 masked moves (`VMem`), and
values joined after the `if` are blended. As in FTLC the condition is a signed
or equality compare. A reduction updated inside the branch works as outside it
(the masked lanes add zero), and an `int` sum into `long` may sit next to a
store. Reversed walks are left out, as FTLC does not take them with a branch
either.

Selects on 64 bit elements compare and blend (`vpcmpgtq`, `vpblendvb`).

`float` and `double` lanes (the branch a floating compare) go through
`rux/irvec`: the arms' loads and stores become `vmaskmovps/pd`, a value chosen
by the branch becomes `vblendvps/pd`, and the `else` arm takes the negated
compare, so NaN lanes follow the same arm as in the scalar loop. Loads and
stores in the arms must be of the loop's element type.

## Not ported

Narrowing from 64-bit elements, and FTLC's
other rewrites and vectorizers (down-counted and constant-bound `int` counters,
nest collapsing, interleave, byte rows and byte records, fill alignment).

The output matches FTLC's shape, not its bytes: value numbers differ.

## Tests

`tests/*.c` are whole programs. Build each with `ftlc-rux.sh` at `-O1` and with
FTLC, and compare what they print.

```sh
FTLC_RUX_STRICT=1 sh rux/ccdriver/ftlc-rux.sh rux/ccfn-vectorize_loops/tests/06_search.c -O1 -o OUT
```
