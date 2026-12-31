# ccast-bitfield-promotion

Severity: HIGH: silent wrong code

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-bitfield-promotion
/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh -o /tmp/port bf.c && /tmp/port      # actual
FTLC_NOCACHE=1 /home/claude/r428/build/stage2 bf.c -o /tmp/ref && /tmp/ref   # expected
```

## Expected (FTLC 0.4.28) and actual

```
expected: 1 / 1 / 1
actual:   0 / 0 / 0
```

## Likely cause

ccast/cty.rux:838 ty_promote and its callers in ccast/expr.rux use the declared type of a bit-field member (unsigned) and never its width. An unsigned bit-field narrower than int promotes to int; FTLC inserts `Cast : int`.

The parser alone shows it too: `rux/ccast/tu.rux < FILE` against `ccparse-corpus/ref/dump.cpp` (`/home/claude/dt/bin/corpusd FILE`), on the text without the #include and printf lines.
