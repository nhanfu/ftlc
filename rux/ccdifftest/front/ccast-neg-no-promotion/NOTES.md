# ccast-neg-no-promotion

Severity: HIGH: silent wrong code (constants of a narrow type only)

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-neg-no-promotion
/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh -o /tmp/port neg.c && /tmp/port      # actual
FTLC_NOCACHE=1 /home/claude/r428/build/stage2 neg.c -o /tmp/ref && /tmp/ref   # expected
```

## Expected (FTLC 0.4.28) and actual

```
expected: -1 / 128 / -200 / 4
actual:   1 / -128 / 56 / 2
```

## Likely cause

ccast/expr.rux:1720-1726: unary minus on a constant wraps to the type of the operand (`ty_wrap(0 - v, ty_of(a))`) and does not promote _Bool/char/short to int first. make_unary (line 540) does promote, so only constants are wrong.

The parser alone shows it too: `rux/ccast/tu.rux < FILE` against `ccparse-corpus/ref/dump.cpp` (`/home/claude/dt/bin/corpusd FILE`), on the text without the #include and printf lines.
