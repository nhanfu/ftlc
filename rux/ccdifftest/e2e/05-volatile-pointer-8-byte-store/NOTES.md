# volatile-pointer-8-byte-store

Severity: HIGH (memory corruption, all levels)
Stage: lowering loses the width, ccemit always uses 8 bytes
Suspected place: rux/ccemit/parts/ops.rux:626-640 (emit_syscall: always movq); rux/ccsema/lower_assign.rux:149-161 (volatile_store_at)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 1 9 3 4 rc=0 
  O0 WRONG: 1 9 0 4 rc=0 
  O1 WRONG: 1 9 0 4 rc=0 
  O2 WRONG: 1 9 0 4 rc=0 
```

Cause: A volatile access through a pointer is `Syscall 0, addr[, value]`. FTLC keeps the access width in the instruction's immediate; the printed text has no width, so ccemit loads and stores 8 bytes. A store through volatile char/short/int* overwrites the bytes after the object (a load reads past it). Locals are hidden by the size of the stack slot.

Fix tried in a private copy: Not tried. The width must be put into the IR text, or the lowering must use Load/Store with a mem type.
