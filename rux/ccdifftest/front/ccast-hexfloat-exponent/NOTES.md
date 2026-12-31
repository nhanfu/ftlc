# ccast-hexfloat-exponent

Severity: MEDIUM: wrong text in the tree dump for |exponent| >= 1000

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-hexfloat-exponent
/home/claude/dt/bin/corpusd in.c   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/ccast/tu.rux /tmp/tu
/tmp/tu < in.c   # actual
```

## Expected (FTLC 0.4.28) and actual

`Float 0x1.1ccf385ebc8ap+1023` / `0x0.0000000000001p-1022` expected; the port prints `p+023` / `p-022`.
Compiled programs are right (checked end to end), only the tree text is wrong.

## Likely cause

ccast/fhex.rux:80-87: the exponent is printed with at most three digits; the thousands digit is missing.
