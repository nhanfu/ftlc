# irlib-nan-inf-call-operand

Severity: MEDIUM: wrong IR in memory, no error

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/irlib-nan-inf-call-operand
export FTLC_NOCACHE=1
/home/claude/r428/irpass-ref lvn in.c --before > /tmp/plain.ir                       # expected
IRREF_FULL=1 /home/claude/r428/irpass-ref lvn in.c --before > /tmp/full.ir
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/irlib/irprint.rux /tmp/irprint
/tmp/irprint < /tmp/full.ir > /tmp/port.ir; diff /tmp/plain.ir /tmp/port.ir
```

## Expected (FTLC 0.4.28) and actual

```
expected: Call @isnan nan
actual:   Call @isnan nan@%N
```
The same for `inf`. The text `nan@%N` is taken into the callee name, so the call has the wrong callee and one operand less for every pass that uses irlib.

## Likely cause

irlib/ir.rux:1079 operand_begins: the characters that may end `nan`/`inf` are space, comma, newline, end and `]`; `@` (64) of the full format is missing. Only the first operand of a Call is read this way. Found in rux/cctests/progs/38_float_special.c.
