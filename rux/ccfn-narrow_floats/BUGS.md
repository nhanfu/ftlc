# narrow_floats port: open bug (arena exhaustion on large blocks)

## Reproducer

`rux/ccfn-narrow_floats/tests/st_arena_straight.c`: a straight-line function with 100 statements of the form
`acc = acc * 0.5 + (double)(float)a[n & 3] * (double)K.0f;` (K = 1..100). A loop variant with 40 unrolled
pairs of statements (`big(float*, int)` in `st_big_function.c`) fails the same way.

Smallest found: 90 statements pass, 100 fail. The 100-statement file is the reproducer.

## Expected

FTLC changes the IR (`irpass-ref narrow_floats F.c --before` differs from `--after`). The port must print the same
IR as `--after` (`cmp.sh` line: `diff=0`).

## Actual

`IRREF_FULL=1 irpass-ref narrow_floats F.c --before | narrow_floats` exits with status 4 ("an arena is too small") and
prints nothing. `cmp.sh` counts it as `diff`, not `unsupported`.

## Cause

`ir::insert_inst` (rux/irlib/ir.rux, around line 2553) copies every instruction of the target block to the end of the
instruction arena, then inserts the new one. Each insertion costs (block size + 1) of the module's `NINST` (131072)
slots, and the old copies are never reclaimed. The port inserts one instruction per narrowed use (`mk_at` in
`narrow_floats.rux`, called from `ext` and from `f32_const`), so a block with about 1000 instructions and about 130 insertions
runs out of slots. The port's own limits were not the cause: a copy of the port with a distinct exit code at each of its
`ir::fail(4)` sites still exited 4, so the failure comes from the module's `take_slot`.

## Ruled out

- The reader and printer: `irprint` (rux/irlib/irprint.rux) reads and prints the 40-unroll input with exit 0.
- The port's own arenas (`NDSC`, `NOPS`, the DFS stack): none of its `ir::fail(4)` sites fired.
- The wrong input format: the FULL format is what `cmp.sh FULL=1` feeds, and the failure occurs before any output.

## Fix direction (not done)

The port should not insert into a block one instruction at a time. It could create the new instructions and rebuild
each changed block once, with `irlib.edit`'s `run_begin` / `run_copy` / `run_new` / `run_end` (one copy per block).
That changes `mk_at`, `mk_before`, `mk_const_before`, `ext` and `f32_const`, and every later read of a new instruction's
position (`vidx`, `reindex`), so it is a restructuring of the port, not a local change. Changing the module's
`NINST` is outside this folder.
