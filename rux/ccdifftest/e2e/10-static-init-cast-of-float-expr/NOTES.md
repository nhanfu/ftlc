# static-init-cast-of-float-expr

Severity: MEDIUM (silent wrong data, all levels)
Stage: driver metadata (rux/ccdriver/meta.rux)
Suspected place: rux/ccdriver/parts/eval.rux:297-300 (ev_ast, N_CAST: evaluates the operand and ignores the cast)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 3 7 125 rc=0 
  O0 WRONG: 0 858993459 4638496509959077888 rc=0 
  O1 WRONG: 0 858993459 4638496509959077888 rc=0 
  O2 WRONG: 0 858993459 4638496509959077888 rc=0 
```

Cause: The cast of a folded floating expression to an integer type is dropped, so the raw IEEE bits of the double (low 4 bytes for int) are written as the initial value. A cast of a plain literal, (int)3.9, is right.

Fix tried in a private copy: Not tried. N_CAST must convert between W_ISF values and the target integer type (fnum::fp_to_int) and wrap to the width.
