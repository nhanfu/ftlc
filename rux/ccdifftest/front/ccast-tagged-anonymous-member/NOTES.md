# ccast-tagged-anonymous-member

Severity: LOW: rare C, silent layout difference

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-tagged-anonymous-member
/home/claude/dt/bin/corpusd in.c   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/ccast/tu.rux /tmp/tu
/tmp/tu < in.c   # actual
```

## Expected (FTLC 0.4.28) and actual

FTLC gives `Int 1` (a tagged struct without a declarator declares no member); the port gives `Int 8` (it is taken as an anonymous member).

## Likely cause

ccast/decl.rux struct member parsing: no check that the member struct has no tag.
