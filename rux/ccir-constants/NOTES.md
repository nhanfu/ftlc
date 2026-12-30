# ccir-constants

`ccir-constants.rux` reads the IR text printed by FTLC `--emit-ir`, runs the
function-local constant-folding passes from `src/ir/constants.cpp` (FTLC 0.4.28), and
prints the resulting IR text in the same format as `rux/ccir/ccir.rux`.

The parser/printer is copied from `ccir`, with a mutable instruction list added per
block (instruction records are linked through `prev`/`next`).  Numeric operands keep
their original spelling when untouched; synthesized integer constants are printed as
decimal numbers.  Block edges and predecessor lists are resolved to block indices
internally; their original block ids are printed.

## What is ported

Ported faithfully from `constants.cpp` and the `cfg.cpp` helpers they call:

- `counted_loop` / `counted_self_loop` / `self_loop` (`cfg.cpp`)
- `propagate_loop_constants`
- `remove_empty_counted_loops`
- `evaluate_constant_loops`
- `fold_counting_loops`
- `count_up_loops`

The driver runs these per function in the pipeline order used in `pipeline.cpp`:
propagate loop constants, remove empty counted loops, fold counting loops (up to 8
rounds), evaluate constant loops, count up loops, remove empty counted loops.  Other
passes are not run because their input data is not in the IR text.

## What is not ported

The following parts of `constants.cpp` need module data or flags that `print.cpp`
does not print, and are not run:

- `pool_constant`, `resolve_local_constants`, `vconst_bytes`: global/local constant
  pool bytes, global sizes/alignment/relocations and the module global table.
- `fold_unwritten_loads` / `fold_unwritten_globals` / `scan_global_uses`: global and
  string bytes, `written_globals`, `readonly`/`tls`, relocation targets, function
  attributes and definitions of which globals are written.
- `search_sorted_tables`, `scan_sorted_tables`, `form_value_tables`,
  `reload_constant_loads`, `constant_local_tables`: global image bytes,
  `written_globals`/`readonly`/`tls`, `lifetime`, and creation of new pool globals.
- `fold_vector_constants` / `vector_shift_immediates`: x86 vector VOp encoding folding,
  `VConst` bytes and target vector-op flags.
- `propagate_constant_arguments` / `propagate_constant_copies`: `main`, runtime and
  `asm_fixes` attributes, and call-target runtime flags.
- `reciprocal_invariant_divisions`: `may_div`, block `cold`, and dominance/loop
  analyses whose inputs include unprinted flags.

## Missing fields that make the ported passes return status 3

The text does not print flags or constant types.  Instead of guessing, the program
exits with status 3 when a ported pass's decision would need one of them:

- `remove_empty_counted_loops`: a self-loop with signed `<` comparison and a step
  greater than 1 would be removed only if its increment has `nsw`; if the loop is
  otherwise eligible (pure, no outside uses), status 3 is returned.
- `count_up_loops`: the source tests `next->nsw` when deciding whether the first
  value is `s` or `s - 1`, and in the `signed >=` bound test.  When the starting value
  is not `above_min` (a non-minimum constant or a `SExt`), or when a `>=` bound is not
  `above_min`, status 3 is returned.
- A compare whose two operands are both integer constants has no visible operand
  width (32 vs 64 bits); if folding that compare needs the width, status 3 is
  returned.

Hidden `Const`/`FConst` instructions and instructions without a result (stores, void
calls, terminators) are not printed with ids by FTLC.  Their ids appear only as gaps
in the printed result ids, so newly created instructions are numbered from
`max_visible_id + 1`.  New constants created by the pass are emitted directly as
numeric operands (FTLC also never prints `Const`/`FConst` instructions).

## Small C programs on which the pass changes the IR

These are inputs for the ported loop passes (the effect is easiest to see on the IR
before later simplification, e.g. with phis and simple loops):

```c
int sum10(void) {
  int s = 0;
  for (int i = 0; i < 10; i++) s += 2 * i + 1;
  return s;
}
```

`fold_counting_loops` / `evaluate_constant_loops` replace the constant-trip loop's
live results with constants (and `propagate_loop_constants` propagates constant
loop-header phis).

```c
int empty_loop(int x) {
  int s = 0;
  for (int i = 0; i < 100; i++) { }
  return x + s;
}
```

`remove_empty_counted_loops` makes the counted self-loop's condition constant (the
loop has no side effects and none of its values are read outside its block).

```c
int reverse_copy(int *dst, const int *src, int n) {
  for (int i = n - 1; i >= 0; --i) dst[i] = src[i];
  return n;
}
```

`count_up_loops` rewrites the descending `i64` loop with step `-1` into an ascending
counter, turning `dst[i]`/`src[i]` addresses into `base + (s - j)` forms.

Also see the existing IR examples in `rux/ccir/tests`, especially
`04_loops.O0.ir`, `04_loops.O3.ir`, `15_shifts.O0.ir`, and `40_loops_complex.O0.ir`.

## Limits and exit status

Arenas are fixed; the input parser limits are the same as `ccir` (input 8 MiB minus
64 KiB, 4096 functions, 32768 blocks, 131072 instructions, 262144 operands, 65536
switch cases, 32768 parameters, 131072 predecessors).  Pass inserts also share the
instruction/operand arenas and end with status 4 if exhausted.

Exit status: `0` success; `3` malformed input or a ported decision needing an
unprinted field; `4` arena/input limit; `1` read/write error.
