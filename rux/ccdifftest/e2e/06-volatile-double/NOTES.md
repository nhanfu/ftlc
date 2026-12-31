# volatile-double

Severity: HIGH (silent miscompile, all levels; -O0 and -O1 give different wrong results)
Stage: lowering (rux/ccsema)
Suspected place: rux/ccsema/lower_assign.rux:73-76, 104-124, 128-161 (volatile_load/store and *_at: result type is always ir::TY_I64)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 1 6 rc=0 
  O0 WRONG: 0 2 rc=0 
  O1 WRONG: 0 0 rc=0 
  O2 WRONG: 0 0 rc=0 
```

Cause: FTLC gives the volatile load the type of the value (`%6:f64 = Syscall 0, %0`); the port always prints `:i64`, so float code reads an FP slot/register that was never written (with --regalloc) or the integer bits. Also a floating constant that is stored loses its type: `= 5` is stored as integer 5, and `volatile double d = 1e19;` is refused by ccemit with status 3 (`Syscall 0, %0, 1e+19`). Seen as `x != x` false for a NaN that came from volatile operands, and (unsigned long)d == 0.

Fix tried in a private copy: Not tried.
