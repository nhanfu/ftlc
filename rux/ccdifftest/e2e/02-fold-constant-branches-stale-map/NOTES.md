# fold-constant-branches-stale-map

Severity: HIGH (silent miscompile, -O1 and up)
Stage: pass ccfn-fold_constant_branches (3rd pass; passes 1-2 alone are right)
Suspected place: rux/ccfn-fold_constant_branches/fold_constant_branches.rux: fold_all (2650) / switch_check (2078, `if nid_get(s) < 0`) / main loop that sets nid to -1 once

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 0 1 rc=0 
  O0 same: 0 1 rc=0 
  O1 WRONG: 0 0 rc=0 
  O2 WRONG: 0 0 rc=0 
```

Cause: switch_check uses the newid arena and needs it to be all -1. main() sets it once, but reach_compact() leaves the block renumbering of the previous function in it. So in the 2nd and later functions of a module, a switch successor is not put in the unique list, and a case is taken to be the same as the default: `Switch %21, default b19, 0: b20, 1: b21` becomes `Br b19` and the code of `case 1` is deleted.

Fix tried in a private copy: Resetting nid to -1 for all blocks after reach_compact() in fold_all fixed the repro.
