# widen_sign_extensions: unsupported inputs (coverage gaps, never a wrong output)

The port has no output differences from FTLC on the inputs it accepts (`diff=0`). It refuses (exit 3) two
kinds of input that FTLC changes. Both refusals happen before any output is written.

## 1. Loops: refused at the reverse-postorder count check (`rpo_check`, site "post != n")

Reproducers: `tests/st_11_loop_long_acc.c`, `tests/st_13_loop_const.c`, and the existing
`tests/01_index_loop.c`, `03_widen_loop_bound.c`, `05_sext_phi.c`, `02_sext_index.c`.

`tests/st_11_loop_long_acc.c`:

```c
long walk(int n) { long s = 0; for (int i = 0; i < n; i++) s += i; return s; }
int main(void) { return (int)walk(4); }
```

Every loop input that FTLC widens is refused at this check. FTLC widens the counter to an i64 phi and
rewrites the compare. The port's DFS from the entry visits fewer blocks than the function has (`post != n`).

What I measured:
- `irpass-ref ... --before` gives a function with 4 blocks (`b0`..`b3`) and the port's own table for it has
  a different block base and count. Under the port's view, `walk` is not a 4-block function.
- Right after `ir::read_all()`, the function-table entries (block base, block count) read back as
  fi0 (0,1), fi1 (2,3), fi2 (8,2), fi3 (10,2), fi4 (13,2), fi5..fi8 all (15,3). The printed module's
  functions, in print order, have (0,1) main, (1,7) `__ftl_exit`, (8,2), (10,2), (12,6) `__ftl_flush`. So
  entries 0, 2 and 3 agree with the print order, while entries 1 and 4 and 5..8 do not. Whether the print
  order is the table's index order is not established.
- The counted-extension port (`widen_counted_extensions`, same irlib reader) prints the same module with
  the right block counts, so the input is fine and the discrepancy is in this port's view of the table.

Not established: the cause. I did not find where the function table gets wrong values for indices 5–8. The
suspects are the function-table reader in `rux/irlib/ir.rux` (read-only for this task) and the order in
which the port's passes touch the table (`pn_normalize_all` runs `insert_inst` before the widening loop;
`insert_inst` does not write the function table, so it is not that). Fixing this needs a change in irlib, or
a finding about the table layout, which is outside this pass.

## 2. Merge phi: refused at the RPO order check (site "rpo order != DFS order")

Reproducer: `tests/st_07_merge_phi.c`:

```c
long f(int a) { if (a > 3) return (long)(a + 2); return (long)(a - 2); }
int main(void) { return (int)f(3); }
```

FTLC's own `rpo=` annotations for this function are b0=0, b1=1, b2=2: the input block order is already
reverse postorder, so FTLC does not reorder it. The port's DFS in `rpo_check` gives an order that differs
from the input, so it refuses. Hand-tracing FTLC's `compute_rpo_now` (src/ir/cfg.cpp) on this CFG gives the
input order, so the port's RPO or its successor lookup disagrees with FTLC here. This is a port discrepancy,
not a documented unsupported case: the header only lists "not in RPO" as unsupported, and this input is in
RPO. I did not find the cause (I did not confirm whether the check runs on this function or on another
function in the module).
