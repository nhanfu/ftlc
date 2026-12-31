# ccast-u64-literal-is-int

Severity: HIGH: silent wrong code

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-u64-literal-is-int
/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh -o /tmp/port u64.c && /tmp/port      # actual
FTLC_NOCACHE=1 /home/claude/r428/build/stage2 u64.c -o /tmp/ref && /tmp/ref   # expected
```

## Expected (FTLC 0.4.28) and actual

```
expected: 6148914691236517205 / 15 / 1 1 / 8 / 1.84467e+19
actual:   0 / 18446744073709551615 / 0 1 / 4 / -1
```
(one value per line in the output). `ULONG_MAX`-style constants written without `ul` get type int and value -1. The ul/ull suffixes work. 0x8000000000000000 up to 2^64-2 are refused with status 3.

## Likely cause

ccast/expr.rux:234-262 literal_type: v holds the 64-bit pattern, so 2^64-1 is -1 and `v <= tok::MAXINT` (and `v <= cty::MASK32` for a u suffix) is true. A negative v must give ulong.

The parser alone shows it too: `rux/ccast/tu.rux < FILE` against `ccparse-corpus/ref/dump.cpp` (`/home/claude/dt/bin/corpusd FILE`), on the text without the #include and printf lines.
