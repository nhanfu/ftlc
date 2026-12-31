# zext-of-i32-elided

Severity: HIGH (silent miscompile, -O1 and up)
Stage: ccemit --regalloc
Suspected place: rux/ccemit/parts/ops.rux:1140 (emit_cast, `op == O_ZEXT && cbits == 32`: `if spc != d`)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 4294967295 rc=0 
  O0 same: 4294967295 rc=0 
  O1 WRONG: -1 rc=0 
  O2 WRONG: -1 rc=0 
```

Cause: ZExt i32->i64 emits nothing when source and destination are the same register. That is only right if the upper half is already zero, but i32 values are kept sign-extended after SExt8/SExt16 (shlq/sarq), and a call result is copied with `movq %rax, reg`. Any function returning unsigned/int whose rax has garbage above bit 31 shows it.

Fix tried in a private copy: Always emitting `movl reg32, reg32` there fixed the repro.
