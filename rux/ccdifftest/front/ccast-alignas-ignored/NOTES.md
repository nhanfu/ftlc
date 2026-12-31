# ccast-alignas-ignored

Severity: MEDIUM: silent wrong layout

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-alignas-ignored
/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh -o /tmp/port alignas.c && /tmp/port      # actual
FTLC_NOCACHE=1 /home/claude/r428/build/stage2 alignas.c -o /tmp/ref && /tmp/ref   # expected
```

## Expected (FTLC 0.4.28) and actual

```
expected: 32 16 0
actual:   8 4 <any>
```

## Likely cause

ccast/decl.rux:60 skip_alignas reads the argument and drops it; the layout and the frame slot never see it. It should be applied, or refused with status 3.

The parser alone shows it too: `rux/ccast/tu.rux < FILE` against `ccparse-corpus/ref/dump.cpp` (`/home/claude/dt/bin/corpusd FILE`), on the text without the #include and printf lines.
