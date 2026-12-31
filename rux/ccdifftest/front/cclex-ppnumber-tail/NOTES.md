# cclex-ppnumber-tail

Severity: LOW: the input is not valid C++

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/cclex-ppnumber-tail
/home/claude/dt/bin/lexd in.cpp   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/cclex/cclex.rux /tmp/cclex
/tmp/cclex < in.cpp   # actual
```

## Expected (FTLC 0.4.28) and actual

FTLC takes the whole rest of the pp-number: `operator""+1` and `operator""u.x`. The port stops after one character: `operator""+` then `1`, `operator""u.` then `x`.

## Likely cause

cclex/cclex.rux:1601 sets G_UDLE to `i + 1`; it should run over the letters, digits, `_`, points and signs after an exponent.
