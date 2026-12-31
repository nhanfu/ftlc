# minus-on-narrow-constant

Severity: MEDIUM (silent miscompile, all levels)
Stage: parser (rux/ccast), constant folding
Suspected place: rux/ccast/expr.rux:1722-1727 (parse_unary, K_MINUS)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: -1 -3 -1 4 rc=0 
  O0 WRONG: 255 65533 1 1 rc=0 
  O1 WRONG: 255 65533 1 1 rc=0 
  O2 WRONG: 255 65533 1 1 rc=0 
```

Cause: Unary minus on a constant of a type narrower than int is folded in that narrow type: ty_wrap(0 - v, ty_of(a)) without the integer promotion. -(unsigned char)1 gives 255. Common with macros such as -(uint8_t)N. Non-constant operands are right, they go through make_unary.

Fix tried in a private copy: `a = conv(a, cty::ty_promote(ty_of(a)))` before the fold fixed the repro.
