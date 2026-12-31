# bool-bitfield-sign

Severity: MEDIUM (silent miscompile, all levels)
Stage: lowering (rux/ccsema)
Suspected place: rux/ccsema/lower_struct.rux:93-111 (extraction: lower_types::unsigned(tk) is not 1 for _Bool)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 1 rc=0 
  O0 WRONG: -1 rc=0 
  O1 WRONG: -1 rc=0 
  O2 WRONG: -1 rc=0 
```

Cause: A _Bool bit-field is read with Shl/Sar (sign extension), so true reads as -1. `if (b.x == 1)` is false.

Fix tried in a private copy: Not tried. Treat _Bool as unsigned in the bit-field paths (188 and 193 too).
