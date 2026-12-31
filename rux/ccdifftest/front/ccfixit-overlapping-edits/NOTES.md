# ccfixit-overlapping-edits

Severity: LOW: the reference is the one that corrupts the file

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccfixit-overlapping-edits
/home/claude/dt/bin/fixit < input   # expected
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux/ccfixit /home/claude/ftlc/rux/ccfixit/ccfixit.rux /tmp/ccfixit
/tmp/ccfixit < input   # actual
```

## Expected (FTLC 0.4.28) and actual

Two overlapping edits in one diagnostic. FTLC writes the rest of the file twice (its own bug: `text.substr(pos, off - pos)` with off < pos in src/support/fixit.cpp:322 underflows). The port writes nothing for the negative gap, which is the sane result but not the same bytes. ccfixit/README.md does not list the difference.

## Likely cause

ccfixit/parts/finish.rux:20 apply_edits_file. Decide: copy FTLC, or document it and report the bug to FTLC.
