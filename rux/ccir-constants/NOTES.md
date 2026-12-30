# ccir-constants

`ccir-constants.rux` reads the IR text printed by FTLC `--emit-ir`, runs the
`constants` pass from `src/ir/constants.cpp` (FTLC 0.4.28) on it, and prints the resulting
IR text in the same format as `rux/ccir/ccir.rux`.

The reference tool `/home/nhanjs/projects/ftlc-oc/_run/irpass-ref` defines the primary
`constants` entry point as `fold_unwritten_globals(m)`.  That is the mode this program
implements.  The parser/printer is copied from `ccir`, with a mutable instruction list
per block and a module-level scan pass.

## What is ported

- `scan_global_uses` (the parts that decide which globals are written or escaped):
  `GlobalAddr` roots, `Add(global, const)` offsets, direct reads, stores, escaped
  uses, and the indexed-address tracking (`Add(global, index)` and constant-offset
  propagation through `Add`).
- `fold_unwritten_globals` for scalar integer loads from unwritten globals in FTLC's
  internal runtime functions (`__ftl_*`).  Those runtime globals are zero-filled; the
  load instruction is removed and every use is replaced by the numeric constant `0`,
  matching the reference printer (which hides `Const` instructions).
- The structural prefix of `fold_bitscan_load` is checked so ordinary indexed loads
  are left alone and real bitscan lookup shapes are not guessed.
- `resolve_local_constants` is checked: a negative `VConst` pool reference (local
  constant bytes are not printed) exits with status 3.

The `constants.cpp` loop passes (`propagate_loop_constants`,
`remove_empty_counted_loops`, `evaluate_constant_loops`, `fold_counting_loops`,
`count_up_loops`) are also present in the file, but the primary `constants` entry point
does not call them.

## What is not ported / exits with status 3

The IR text has no global table: global names, sizes, initial bytes, readonly/tls
flags and relocations are not printed.  Therefore:

- A candidate scalar load from an unwritten global in a non-runtime function (or a
  function not named `__ftl_*`) exits with status 3: its initial bytes (zero or
  nonzero) and size/relocations are unknown.  This covers `09_mem.c`, `19_globl.c`
  and `constants.c` (where the reference folds a zero-initialized static global).
- A load through `StrAddr` or a relocation to a string exits with status 3: string
  bytes and indexes are not printed (`10_strings.c`).
- Bitscan lookup shapes outside the runtime functions exit with status 3: the table
  bytes determine whether the fold succeeds.
- Vector or floating-point global load folds exit with status 3 (constant pool /
  float spelling data not available).
- `VConst #negative` local constants exit with status 3.
- Other unported module passes (`fold_unwritten_loads` called on strings/tables,
  `search_sorted_tables`, `scan_sorted_tables`, `form_value_tables`,
  `reload_constant_loads`, `constant_local_tables`, `fold_vector_constants`,
  `vector_shift_immediates`, `propagate_constant_arguments`,
  `reciprocal_invariant_divisions`) are not run.

Hidden `Const`/`FConst` instructions and instructions without a result (stores, void
calls, terminators) are not printed with ids by FTLC, so visible ids have gaps; folded
loads are removed rather than renumbered.

## Small C programs where the pass changes the IR

```c
int answer(void) { return 42; }
int main(void) { return answer(); }
```

FTLC's runtime support functions load several never-written runtime globals (for
example the flush pointer and exit hook); `fold_unwritten_globals` folds those loads to
`0`.

```c
static int g;
int constants(void) { return g; }
int main(void) { return constants(); }
```

The reference folds the load of `g` to `0` (`rux/ccir-ref/tests/constants.c`).  This
port exits with status 3 because the initial value and size of `g` are not in the IR
text.

```c
int a = 1;
static int b = 2;
const int c[4] = {3, 4, 5, 6};
int main(void) { return a + b + c[0] + c[3]; }
```

The reference folds initialized globals to `1`, `2`, `3`, `6` (`09_mem.c`/`19_globl.c`
style).  This port exits with status 3 rather than guessing the initial bytes.

## Limits and exit status

Fixed arenas; parser limits match `ccir` (input 8 MiB minus 64 KiB, 4096 functions,
32768 blocks, 131072 instructions, 262144 operands, 65536 switch cases, 32768
parameters, 131072 predecessors).  Global index arrays hold 262144 entries.

Exit status: `0` success; `3` malformed input or a decision needing unprinted global
data/flags; `4` arena or input limit; `1` read/write error.
