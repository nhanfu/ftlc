# cclex-int-suffix-before-sign

Severity: HIGH: valid, common code is lexed wrong

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/cclex-int-suffix-before-sign
/home/claude/dt/bin/lexd in.cpp   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/cclex/cclex.rux /tmp/cclex
/tmp/cclex < in.cpp   # actual
```

## Expected (FTLC 0.4.28) and actual

`5u+1` must be `5U`, `+`, `1`. The port gives `5`, `identifier operator""u+`, `1`: the operator is lost. `5u + 1` (with a space) is right.

## Likely cause

cclex/cclex.rux:1590 `u + l + ll > 0 && (c2 == 43 \|\| c2 == 45 \|\| c2 == 46)`. The reference does this for `.` (`1u.`) and for a hex `e`/`E` before a sign, not for a suffix before `+` or `-`. This was added for cclex-fuzz/FINDINGS.md family B; that family is about `.` and `0xe+`.
