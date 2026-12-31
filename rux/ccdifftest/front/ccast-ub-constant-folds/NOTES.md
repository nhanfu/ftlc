# ccast-ub-constant-folds

Severity: LOW: undefined behaviour, differs from FTLC

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-ub-constant-folds
/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh -o /tmp/port ub.c && /tmp/port      # actual
FTLC_NOCACHE=1 /home/claude/r428/build/stage2 ub.c -o /tmp/ref && /tmp/ref   # expected
```

## Expected (FTLC 0.4.28) and actual

```
expected: 2 -2147483648 1 / -2147483648 0
actual:   0 1 0 / 1410065408 7168
```
These are undefined in C; FTLC masks the shift count and saturates the conversion as x86 does.

## Likely cause

ccast/expr.rux:350 (the constant folder of N_SHL/N_SHR gives 0 for a count >= width and keeps the value for a negative one) and the float to int case of conv (ccast/expr.rux:162), which wraps modulo 2^32.

The parser alone shows it too: `rux/ccast/tu.rux < FILE` against `ccparse-corpus/ref/dump.cpp` (`/home/claude/dt/bin/corpusd FILE`), on the text without the #include and printf lines.
