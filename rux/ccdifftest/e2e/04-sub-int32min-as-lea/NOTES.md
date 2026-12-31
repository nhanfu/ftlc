# sub-int32min-as-lea

Severity: MEDIUM (silent miscompile, -O1 and up, one constant)
Stage: ccemit --regalloc, and ccasm accepts the bad text
Suspected place: rux/ccemit/parts/ops.rux:794 (emit_arith, O_SUB); rux/ccasm/ccasm.rux:2400-2419 (no range check of a base-register displacement)

Command:

    RUL_LANG=/home/claude/nhanfu/rul-lang rux/ccdriver/ftlc-rux.sh -O1 -o x repro.c && ./x
    FTLC_NOCACHE=1 /home/claude/r428/build/stage2 -O1 -o r repro.c && ./r

Result at commit 5cc44b8 (ref = FTLC 0.4.28):

```
  ref: 2147483653 rc=0 
  O0 same: 2147483653 rc=0 
  O1 WRONG: -2147483643 rc=0 
  O2 WRONG: -2147483643 rc=0 
```

Cause: `x - (-2147483648)` is emitted as `leaq 2147483648(%r8), %r8`: the check is on sv, but the printed value is 0 - sv. ccasm then truncates the displacement to 32 bits instead of refusing it, so 2^32 is lost.

Fix tried in a private copy: Checking imm_fits32(0 - sv) fixed the repro. ccasm should fail with M_RANGE for such a displacement, as it does for the absolute form.
