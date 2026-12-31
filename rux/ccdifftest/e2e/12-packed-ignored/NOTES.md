# packed-ignored

Severity: MEDIUM (silent wrong layout, all levels)
Stage: predefined macros of the preprocessor stage
Suspected place: rux/ccast/inc/predef-c.txt:425 (`#define __attribute__(x)`)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 5 rc=0 
  O0 WRONG: 8 rc=0 
  O1 WRONG: 8 rc=0 
  O2 WRONG: 8 rc=0 
```

Cause: Every attribute is erased, so packed (and aligned) has no effect: size 8 instead of 5. Binary formats and structs shared with libc or other objects are laid out wrongly, with no message.

Fix tried in a private copy: Not tried. At least packed/aligned should be refused rather than dropped.
