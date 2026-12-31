# cclex-float-overflow-spelling

Severity: LOW

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/cclex-float-overflow-spelling
/home/claude/dt/bin/lexd in.cpp   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/cclex/cclex.rux /tmp/cclex
/tmp/cclex < in.cpp   # actual
```

## Expected (FTLC 0.4.28) and actual

FTLC spells an f literal that overflows float as its value, `inff`; the port keeps the source text. The value (inf) is the same.

## Likely cause

cclex/cclex.rux:2300 finish_value.
