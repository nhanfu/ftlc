# ccfn-vectorize_loops: FTLC `vectorize_loops`

Port of part of `vectorize_loops` from FTLC 0.4.28 `src/ir/vectorize.cpp` on
`rux/irlib`. This is the pass `rux/ccdriver/ftlc-rux.sh` runs (x86-64, AVX2
vectors only, no AVX-512). `rux/ccfn-vectorize/` is an older copy with only
part of it.

```sh
"$RUL_LANG/rux/build/ruxc" --lib="$PWD/rux" rux/ccfn-vectorize_loops/vectorize_loops.rux OUT
```

## Ported

A loop is one block that counts an `i64` up by 1 to an invariant bound. It may
be entered by a branch or by a guard (`if (n > 0)` before the loop).

- Float and double loops: `FloatVectorizer`, in `rux/irvec/vec.rux`
  (elementwise, in-order sums, match counts, `i32` conversions, sqrt, fma, abs,
  neg).
- Fill: `a[i] = v` for 32- and 64-bit elements.
- Elementwise: `i32`/`i64` loads and stores with add, sub, and, or, xor, and
  `i32` mul, with invariant operands and the overlap guard.
- Integer reductions: one `i32` or `i64` accumulator (add, and, or, xor) over
  `i32` or `i64` elements, including `i32` elements widened into an `i64` sum,
  with add, sub, and, or, xor, `i32` mul and constant shifts in the terms.

## Not ported

- Integer reductions: min, max, counting and compares, byte and 16-bit
  elements, sums of absolute differences.
- Search loops, interleaved arrays, permutations, reversed and strided loads.
- Down-counting loops, `int` counters, steps other than 1, loops of more than
  one block.
- `collapse_nests`, `align_fill_loops` and the rewrites FTLC runs before
  vectorizing.

The output matches FTLC's shape, not its bytes: value numbers differ.

## Tests

`tests/*.c` are whole programs. Build each with `ftlc-rux.sh` at `-O1` and with
FTLC, and compare what they print.

```sh
FTLC_RUX_STRICT=1 sh rux/ccdriver/ftlc-rux.sh rux/ccfn-vectorize_loops/tests/02_reductions.c -O1 -o OUT
```
