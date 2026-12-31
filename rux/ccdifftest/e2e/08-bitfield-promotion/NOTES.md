# bitfield-promotion

Severity: MEDIUM (silent miscompile, all levels)
Stage: type checker (rux/ccast)
Suspected place: rux/ccast/expr.rux:1549-1558 (member_path sets the node type to the declared type); rux/ccast/cty.rux:838 (ty_promote knows only the type)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 1 1 1 4 rc=0 
  O0 WRONG: 0 0 0 8 rc=0 
  O1 WRONG: 0 0 0 8 rc=0 
  O2 WRONG: 0 0 0 8 rc=0 
```

Cause: A bit-field narrower than int (or an int-width signed one) must promote to int whatever its declared type. The port keeps unsigned / unsigned long / long, so comparisons, shifts and conversions of s.a - 2 are wrong. FTLC, GCC and Clang agree on the expected output.

Fix tried in a private copy: Not tried. Promotion must look at the field width of an N_MEMBER node.
