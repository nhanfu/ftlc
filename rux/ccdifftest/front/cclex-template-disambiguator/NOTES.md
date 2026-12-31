# cclex-template-disambiguator

Severity: MEDIUM: only on text that has not been through `ftlc -E` (its output no longer has the word; 77 preprocessed files, 85 MB, match)

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/cclex-template-disambiguator
/home/claude/dt/bin/lexd in.cpp   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/cclex/cclex.rux /tmp/cclex
/tmp/cclex < in.cpp   # actual
```

## Expected (FTLC 0.4.28) and actual

FTLC drops `template` after `.`, `->` and `::`. The port prints the token.

## Likely cause

cclex/cclex.rux: this rule of the reference lexer is not ported.
