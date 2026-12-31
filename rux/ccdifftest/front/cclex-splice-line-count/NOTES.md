# cclex-splice-line-count

Severity: LOW

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/cclex-splice-line-count
/home/claude/dt/bin/lexd in.cpp   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/cclex/cclex.rux /tmp/cclex
/tmp/cclex < in.cpp   # actual
```

## Expected (FTLC 0.4.28) and actual

After a character literal with a u8/u/U/L prefix and then a backslash-newline, FTLC gives `b` line 1; the port gives line 2, and the following columns differ. A string literal that starts with a splice moves the end-of-file position in the same way.

## Likely cause

cclex/cclex.rux count_lines and the splice marks of prefixed literals.
