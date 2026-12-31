# ccfn-vectorize: FTLC `vectorize_loops` / `vectorize`

Port of `vectorize_loops` from FTLC 0.4.28 `src/ir/vectorize.cpp` on
`rux/irlib`.  The program reads the IR text (full or plain format) and prints
the plain format.

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast
"$RUL_LANG/rux/build/ruxc" --lib="$PWD/rux" rux/ccfn-vectorize/vectorize.rux OUT
```

## Ported

- The early loop check of `vectorize_loops`.
- The simplest `IntVectorizer` fill loop: an `i64` counter stepping by 1, an
  `i32` array store of a constant or loop-invariant `i32` value, with the
  guard, `v256` vector loop, scalar tail and exit joining.

## Not ported

- All other vectorizers and forms (`FloatVectorizer`, byte-row/SAD, interleave,
  search, and the load/store, reduction, narrowing, counter and flat-loop forms
  of `IntVectorizer`), plus `collapse_nests` and `align_fill_loops`.
- The preliminary rewrites of `vectorize_loops` (`narrow_truncated_arith`,
  `merge_second_counters`, `offset_latch_tests`, `select_index_loads`,
  `choose_addends`, `down_counted_loop`, `widen_constant_counter`,
  `index_counted_loop`, byte-record rewriting).

When a source needs runner passes that shape self-loops (FTLC's `merge_loop_entries`
etc.), pass them with `IRREF_PREP`.  The fill test uses:

```sh
EXTRA=$PWD/rux/ccfn-vectorize/tests FULL=1 \
IRREF_PREP=local_value_numbering,simplify,simplify_cfg,merge_loop_entries,eliminate_dead_code,canonicalize_constants \
TMPDIR=/tmp/vec /home/nhanjs/projects/ftlc-oc/_run/cmp.sh vectorize_loops OUT
```

## What irlib does not express

- The bytes of local constants (`Function::local_consts`, referenced by a
  `VConst` with a negative immediate) are not printed in the IR text; only the
  count is in `local_consts=N`.  Creating or comparing a `VConst` whose bytes
  matter cannot be done faithfully from the text.  The fill loop needs no
  `VConst`.
- Module globals' data bytes are available in the full format, but the
  per-function local constant pool values are not.

`tests/` holds the fill test (`01`) and elementwise tests (`02`-`07`: add,
axpy with a broadcast, in-place scale, a 1001-element remainder, a short trip,
and `i64` add).  Comparison with the command above:
`vectorize_loops: same=55 (of which FTLC changed the IR: 6 of 6) diff=0 unsupported=0`.
Without the `IRREF_PREP` passes FTLC does not vectorize these, so the prep list
is needed to exercise the port.
