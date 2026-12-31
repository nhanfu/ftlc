# increport-duplicate-warning

Severity: LOW

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/increport-duplicate-warning
/home/claude/dt/bin/report < input.in   # expected (on stderr)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/ccincreport/increport.rux /tmp/increport
/tmp/increport < input.in   # actual
```

## Expected (FTLC 0.4.28) and actual

An unguarded header included twice gives the same edge twice. FTLC prints the warning `h1.h:1:1: unused include "h2.h"` once and ends with `3 warnings`; the port prints it twice and ends with `4 warnings`.

## Likely cause

FTLC drops a warning with the same file, line, column and text (src/support/diag.cpp:682, seen_warnings). ccincreport/increport.rux:1936 has no such check. The `ftlc -Winclude` graph I tried did not contain a repeated edge, so this may need hand-made input.
