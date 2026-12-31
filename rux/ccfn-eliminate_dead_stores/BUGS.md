# eliminate_dead_stores: unresolved cases

Stress run against FTLC 0.4.28 (`src/ir/dse.cpp`) with `cmp.sh` (FULL=1). No test produced a different output from
FTLC. The open items are inputs where the port exits 3 (unsupported) and FTLC changes the IR.

## 1. A call to `memset` exits 3 (FTLC changes the IR)

Minimal C (`tests/st_22_memset_zero.c`):

```c
int mz(int a) {
    char b[8];
    b[0] = 1;
    b[0] = 2;
    __builtin_memset(b, 0, 8);
    return b[1] + a;
}
int main(void) { return mz(3); }
```

- FTLC: `trim_zero_fills` (dse.cpp) treats the zero `memset` on the local as a fill and folds the load of `b[1]` to the
  constant 0. The IR changes from `%17 = Load.si8 %16; %19 = Add %17, %2` to `%19 = Add 0, %2`.
- Port: exits 3. `is_memset` is checked in `dse_func` and in `dse_check` (`eliminate_dead_stores.rux`), so any
  function that calls `memset` is refused.
- Ruled out: the escape path (not reached, the refusal is earlier); a store through a parameter (now accepted, see
  `st_21`). A non-zero `memset` (`__builtin_memset(b, 7, 8)`) is also refused by the port while FTLC does not change
  that IR, so this is a refusal, not an output difference.
- Missing: FTLC's `lowered_fill` (a zero `memset` counted as a store, and as a read in phase 1), and `trim_zero_fills`
  (the fill trim and the load fold). Both are outside the dead-store rules.

## 2. `no_capture` list: parsed but not exercised by any corpus input

The escape rule reads the callee's `no_capture` list from the full format (`callee_nocap`, `list_at`, copied from the
hoist_loop_invariants port). No corpus input prints `no_capture=` in its `--before` dump, so the port only runs the
absent-key path, where every alloca passed to a call escapes. That path matches FTLC on all probes. The list path is
checked only by reading the code. If a harness ever prints `no_capture`, check it against FTLC before trusting it.
