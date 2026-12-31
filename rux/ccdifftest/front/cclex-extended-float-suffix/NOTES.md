# cclex-extended-float-suffix

Severity: HIGH: valid C++23 is lexed wrong

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/cclex-extended-float-suffix
/home/claude/dt/bin/lexd in.cpp   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/cclex/cclex.rux /tmp/cclex
/tmp/cclex < in.cpp   # actual
```

## Expected (FTLC 0.4.28) and actual

Each literal is one token in FTLC (`1.5f32` is spelled `1.5f`). The port adds a false `identifier operator""f16` (f32, f64, f128, bf16) after each.

## Likely cause

cclex/cclex.rux:2438-2450 (scan of the floating suffix) knows only f, F, l and L; the C++23 suffixes go to the user-defined branch.
