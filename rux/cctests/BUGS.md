# Bugs found by rux/cctests

Each section is one program that fails (under the options of its `Opts:` line) and is not fixed here. `run.sh` reads the
`## NAME` headings and the `Opts:` lines; a failure that is not listed makes it exit 1. The stage is the one that
produces the wrong result or refusal, as far as the IR and the driver's exit status show. Reduced programs are in
`reduced/`. The driver's stages exit with 10 (pp), 11 (pf), 12 (meta), 13 (lower), 14 (va); see `rux/ccdriver/ftlc-rux.sh`.

## fnptr_libc

Opts: -O0 -O1
Reduced: the program itself (`reduced/fnptr_libc.c`).
Stage: lower. A function designator used as a value becomes an integer function id: the lowered IR has
`Call @qsort %0, 2, 4, 16`, and ccemit emits the 16 as it is (`movabsq $16, %rcx`). libc then calls address 16 and
crashes (segfault). FTLC's own binary is statically linked and understands its own ids, so the reference runs fine.

## 09_qsort

Opts: -O0 -O1
Reduced: `reduced/fnptr_libc.c`.
Stage: lower, as in `fnptr_libc`.

## 10_bsearch

Opts: -O0 -O1
Reduced: `reduced/fnptr_libc.c` (the same comparator passed to libc).
Stage: lower, as in `fnptr_libc`.

## div_struct

Opts: -O0 -O1
Reduced: the program itself (`reduced/div_struct.c`).
Stage: lower. The lowered IR is `Call @div %2, -17, 5`: an 8-byte struct returned by an external function (`div_t`,
returned in `rax`) gets a hidden struct-return pointer as its first argument, so the arguments shift and the result is
0 0 where FTLC prints -3 5.

## 34_div_abs

Opts: -O0 -O1
Reduced: `reduced/div_struct.c`.
Stage: lower, as in `div_struct`.

## atexit_link

Opts: -O0 -O1
Reduced: the program itself (`reduced/atexit_link.c`).
Stage: the link step was ccemit (fixed: it now emits a weak, hidden `__dso_handle`, which glibc's `atexit` needs).
The program now links but still crashes when it runs, because `atexit(bye)` receives a function id, not an address
(stage: lower, as in `fnptr_libc`). It stays listed until that is fixed.

## 36_atexit_exit

Opts: -O0 -O1
Reduced: `reduced/atexit_link.c`.
Stage: lower, as in `fnptr_libc` (the link is fixed; see `atexit_link`).

## 33_vfprintf_wrap

Opts: -O0 -O1
Reduced: `reduced/va_int.c` (the same forwarding, with `vfprintf`).
Stage: ccemit. `vprintf` gets a real va_list (fixed in ccemit, see `rux/ccemit/parts/abi.rux`), but `vfprintf`,
`vsprintf` and `vsnprintf` are not wrapped: the proof slice of ruxc ran out of space when they were added, so they still
get the packed frame as their va_list.

## isnan_macro

Opts: -O0 -O1
Reduced: the program itself (`reduced/isnan_macro.c`).
Stage: meta. The preprocessor expands `isnan(2.0)` to `__builtin_isnan (2.0)`, and meta refuses the builtin (exit 12).
`math.h` is in the supported list of `rux/ccdriver/README.md`.

## 17_math

Opts: -O0 -O1
Reduced: `reduced/isnan_macro.c`.
Stage: meta, as in `isnan_macro`. The rest of `17_math.c` (cbrt, round, hypot, sin, pow) is correct.

## limits_macro

Opts: -O0 -O1
Reduced: the program itself (`reduced/limits_macro.c`).
Stage: pp. `limits.h` is not in the supported header list, so its macros (`LONG_MIN`, `ULONG_MAX`, `INT_MAX`) are not
expanded, and the unexpanded name is refused by meta (exit 12). The refusal should name the header.

## 16_stdint

Opts: -O0 -O1
Reduced: `reduced/limits_macro.c`.
Stage: pp, as in `limits_macro`.

## float_macro

Opts: -O0 -O1
Reduced: the program itself (`reduced/float_macro.c`).
Stage: pp. `float.h` is not supported and its macros are not expanded, as in `limits_macro`.

## 38_float_special

Opts: -O0 -O1
Reduced: `reduced/float_macro.c`.
Stage: pp, as in `float_macro`.

## vla

Opts: -O0 -O1
Reduced: the program itself (`reduced/vla.c`).
Stage: meta. The driver's meta stage refuses the variable length array `int a[n]` (exit 12). FTLC's lowering accepts it
(`lower-ref` exits 0), and VLAs are C99 and not in the supported subset of `rux/ccdriver/README.md`.

## 39_vla_const

Opts: -O0 -O1
Reduced: `reduced/vla.c`.
Stage: meta, as in `vla`. The `const volatile` part of the program is correct (it prints 4).
