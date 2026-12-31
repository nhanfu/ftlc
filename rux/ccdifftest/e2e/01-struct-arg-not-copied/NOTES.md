# struct-arg-not-copied

Severity: HIGH (silent miscompile, all levels)
Stage: lowering (rux/ccsema)
Suspected place: rux/ccsema/lower_expr.rux:664-692, the right-to-left branch taken when e_effects_need_order(args)==1 && e_all_scalar(args)==1

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 0 rc=0 
  O0 WRONG: 5 rc=0 
  O1 WRONG: 5 rc=0 
  O2 WRONG: 5 rc=0 
```

Cause: A struct argument that is a plain variable, in a call where another argument has a side effect (any call), is passed as a pointer to the original object. The callee then writes into, or aliases, the caller's object. The left-to-right branch (line 693 on) makes the copy into the amap slot 2*a+1; the right-to-left branch does not. e_scalar_temp only rejects struct CALL/ASSIGN/COND, not struct variables.

Fix tried in a private copy: Repeating the copy block of the left-to-right branch in the right-to-left branch fixed the repro and all fuzz failures of this kind.
