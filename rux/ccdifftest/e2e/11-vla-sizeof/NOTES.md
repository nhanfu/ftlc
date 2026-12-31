# vla-sizeof

Severity: MEDIUM (silent wrong value, all levels)
Stage: parser (rux/ccast)
Suspected place: rux/ccast/decl.rux:1225-1235 (a VLA becomes a pointer variable)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 20 rc=0 
  O0 WRONG: 8 rc=0 
  O1 WRONG: 8 rc=0 
  O2 WRONG: 8 rc=0 
```

Cause: sizeof of a variable-length array gives 8 (the pointer) instead of n * sizeof(int). memset(a, 0, sizeof a) then clears only part of the array.

Fix tried in a private copy: Not tried. If the size is not tracked, sizeof of a VLA should be refused.
