# fold_branch_conditions: unresolved cases

## 1. Depth (bound) mode is refused (exit 3) where FTLC emits a Select bound

**Minimal C** (`tests/st_bound_loop_lt.c`; also `st_bound_loop_gt.c`, `st_bound_loop_or_unsigned.c`,
`st_bound_loop_unsigned.c`, `st_bound_nested_loop.c`):

```c
int f(int x, int n) {
  int r = 0;
  for (int i = 0; i < 4; i++) if (x < n && x < 10) r += i;
  return r;
}
```

**Reproduce:** the standard compare shows nothing (these files are `same` without a prep). The case appears only with the
prep that makes FTLC take the depth path:

```
IRREF_PREP=canonicalize_constants FULL=1 EXTRA=<worktree>/rux/ccfn-fold_branch_conditions/tests \
  TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-cw-t1 /home/nhanjs/projects/ftlc-oc/_run/cmp.sh \
  fold_branch_conditions /tmp/cwt1-fold_branch_conditions/bin
```

Result: `same=74 diff=0 unsupported=5`. The five refused inputs are the five files above.

**What FTLC does:** `bound_pairs` returns true (b1 tests `x < n`, its successor b2 tests `x < 10`), so `merged_bound`
runs. The bound `n` is defined at loop depth 0 and b1 is at depth 1, so it rewrites the t1 compare as `x < bound`,
where `bound = Select(Slt(n, 10), n, 10)` is built in the dominator of b1. With the prep, FTLC emits that Select; without
it, FTLC falls back to a plain And.

**What the port does:** `bound_pairs()` in `fold_branch_conditions.rux` (about line 943) computes the flag. When a
merge needs it, `pass_fn` calls `fail(3)` (about line 1200). The port reads the IR and has no dominator tree or loop depth,
so it cannot place the bound.

**Ruled out:** without the prep, FTLC emits a plain And/Or and the port matches it (diff=0). The refusal is explicit
(exit 3, documented in the header), not a silent drop. The IR block record (`rux/irlib/ir.rux`, `BK_*`) has no
`loop_depth` or `idom` field.

**What would settle it / the fix:** port `compute_rpo`, `compute_dominators` and `compute_loop_depth`
(`src/ir/cfg.cpp` around lines 232-660) into the port, then port `merged_bound` (`src/ir/condchain.cpp`), including the
insertion index rule (`p->insts.size() - 1`, moved back over a CondBr whose condition is defined just before it) and
the Select/compare/constant build. This is a substantial addition, so it was not attempted in this pass.
