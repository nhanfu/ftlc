# cclex-alt-token-before-hash

Severity: LOW

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/cclex-alt-token-before-hash
/home/claude/dt/bin/lexd in.cpp   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/cclex/cclex.rux /tmp/cclex
/tmp/cclex < in.cpp   # actual
```

## Expected (FTLC 0.4.28) and actual

FTLC gives `||` spelled `or`; the port gives `identifier or`. Same for not, and_eq, bitand and the others.

## Likely cause

cclex/cclex.rux: the test for what may follow an alternative token does not include `#`.
