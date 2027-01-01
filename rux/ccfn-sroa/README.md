# rux/ccfn-sroa: the sroa passes of FTLC (src/ir/memory.cpp) on the module irlib.ir

Reference: FTLC 0.4.28 (`/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base`), through `irpass-ref`.

| Piece | Where | Compared with | State |
|---|---|---|---|
| `promote_allocas` (mem2reg), the prerequisite of every sroa variant | `sroa/promote.rux` (module, `promote::run`), `mem2reg.rux` (program) | `cmp.sh mem2reg BIN` | matches: 56 of 56 files that FTLC changes (48 corpus + 8 in `tests/`); plain format exits 3 |
| `sroa`, `sroa_fields`, `sroa_small_fields` | `../irsroa/split.rux` (module, `split::run(fi, how)`: HOW_SMALL 1, HOW_FIELDS 2), `sroa.rux` (program, default options) | `irpass-ref` with `IRREF_FULL=1`, split then `promote::run` | every function without vector types matches; the differences left are vector locals (not ported) and attributes lost when the split and the promotion run as two programs (`; mem=`, `; lifetime=1`) |

Not ported: vector locals and vector accesses of `sroa` (FTLC src/ir/memory.cpp).

The split keeps the constants typed (`fir::keep_consts(1)`) when its output goes to the promotion in full format.
The split and `sroa.promote` cannot be in one program (more than 64 regions).

Build (from the worktree root):

```sh
RUXC=/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc
$RUXC --lib=$PWD/rux --lib=$PWD/rux/ccfn-sroa rux/ccfn-sroa/mem2reg.rux OUT
FULL=1 EXTRA=$PWD/rux/ccfn-sroa/tests /home/nhanjs/projects/ftlc-oc/_run/cmp.sh mem2reg OUT
```
