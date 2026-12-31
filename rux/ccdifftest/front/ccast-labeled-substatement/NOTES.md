# ccast-labeled-substatement

Severity: HIGH: silent wrong code (no diagnostic, exit 0)

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-labeled-substatement
/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh -o /tmp/port label.c && /tmp/port      # actual
FTLC_NOCACHE=1 /home/claude/r428/build/stage2 label.c -o /tmp/ref && /tmp/ref   # expected
```

## Expected (FTLC 0.4.28) and actual

```
expected: 1 11  6 5  2 1
actual:   11 11  5 5  2 2
```
With `while (a) L: { ... }` the loop body becomes empty and the program hangs.

## Likely cause

ccast/stmt.rux:247-256: parse_stmt returns the label alone and leaves the statement after it as "the next item". That is right inside a block, but when parse_stmt is called for the body of if/else/while/for/do/switch the labelled statement falls out of the body. FTLC gives Block(Label, statement).

The parser alone shows it too: `rux/ccast/tu.rux < FILE` against `ccparse-corpus/ref/dump.cpp` (`/home/claude/dt/bin/corpusd FILE`), on the text without the #include and printf lines.
