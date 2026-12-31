# rux/ccfn-sroa: the sroa passes of FTLC (src/ir/memory.cpp) on the module irlib.ir

Reference: FTLC 0.4.28 (`/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base`), through `irpass-ref`.

| Piece | Where | Compared with | State |
|---|---|---|---|
| `promote_allocas` (mem2reg), the prerequisite of every sroa variant | `sroa/promote.rux` (module, `promote::run`), `mem2reg.rux` (program) | `cmp.sh mem2reg BIN` | matches: 56 of 56 files that FTLC changes (48 corpus + 8 in `tests/`); plain format exits 3 |
| `sroa` (default options) | not started | `cmp.sh sroa BIN` | the corpus has no file it changes (0 of 57); needs its own test files |
| `sroa_fields` | not started | `cmp.sh sroa_fields BIN` | the corpus has no file it changes (0 of 57); needs its own test files |
| `sroa_small_fields` (small, fields, promote) | not started | `cmp.sh sroa_small_fields BIN` | changes all 57 corpus files; needs the scan and split below plus the mem2reg above |

Still missing for the sroa passes (FTLC src/ir/memory.cpp, lines 415-1317):

- `index_bounds`, `array_extent`, `LocalScan` (`Access`, `Region`, `note`, `update`), `scan_all_local_accesses`, the
  recheck path with `other_local_use` and `var_index` (lines 415-616);
- `offsets_from_bases` (lines 15-42), used by the scan;
- `split_scalar_allocas_scanned` (lines 617-823) with its use of `or_part` (825-860);
- for `sroa` and `sroa_fields` only: `split_mixed_width_accesses`, `cut_copy_chains`, `split_mixed_then_scalar`
  (lines 899-1281), used when `fields` is off.

Build (from the worktree root):

```sh
RUXC=/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc
$RUXC --lib=$PWD/rux --lib=$PWD/rux/ccfn-sroa rux/ccfn-sroa/mem2reg.rux OUT
FULL=1 EXTRA=$PWD/rux/ccfn-sroa/tests /home/nhanjs/projects/ftlc-oc/_run/cmp.sh mem2reg OUT
```
