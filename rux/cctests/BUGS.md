# Bugs found by rux/cctests

Each section is one program that fails (under the options of its `Opts:` line) and is not fixed here. `run.sh` reads the
`## NAME` headings and the `Opts:` lines; a failure that is not listed makes it exit 1. The stage is the one that
produces the wrong result or refusal, as far as the evidence shows. Reduced programs are in `reduced/`.

## fnptr_libc

Opts: -O0 -O1
Reduced: the program itself (`reduced/fnptr_libc.c`).
Stage: lower / meta. A function designator passed as a value (here `cmp` to `qsort`) becomes a function id
(`fnid`, see `rux/ccdriver/README.md`), and that id reaches libc unchanged: `movabsq $16, %rcx` in the call, not the
address of `cmp`. libc then calls address 16 and crashes (segfault). FTLC's own binary is statically linked and passes
its own ids, so the reference runs fine.

## 09_qsort

Opts: -O0 -O1
Reduced: `reduced/fnptr_libc.c`.
Stage: lower / meta, as in `fnptr_libc`.

## 10_bsearch

Opts: -O0 -O1
Reduced: `reduced/fnptr_libc.c` (same comparator passed to libc).
Stage: lower / meta, as in `fnptr_libc`.

## div_struct

Opts: -O0 -O1
Reduced: the program itself (`reduced/div_struct.c`).
Stage: lower. An 8-byte struct returned by an external function (`div_t`, returned in `rax`) gets a hidden
struct-return pointer in `rdi`, so `div` receives the pointer as its first argument and the numbers shift. The
result is 0 0 where FTLC prints -3 5. The program that shows it is `34_div_abs.c`.

## 34_div_abs

Opts: -O0 -O1
Reduced: `reduced/div_struct.c`.
Stage: lower, as in `div_struct`.

## atexit_link

Opts: -O0 -O1
Reduced: the program itself (`reduced/atexit_link.c`).
Stage: link (the `ld` step of `ftlc-rux.sh`). `atexit` from glibc's `libc_nonshared.a` refers to `__dso_handle`, which
the link line does not provide ("undefined reference to `__dso_handle`"). Any program that calls `atexit` fails to
link.

## 36_atexit_exit

Opts: -O0 -O1
Reduced: `reduced/atexit_link.c`.
Stage: link, as in `atexit_link`.

## va_int

Opts: -O0 -O1
Reduced: the program itself (`reduced/va_int.c`).
Stage: va.rux (the variadic step of the driver), probably. A user variadic function that forwards its arguments with
`va_list` to `vprintf` reads the integer arguments wrongly: `lg("%d\n", 7)` prints a garbage number, and `%s` after
`%d` crashes. Floating-point arguments are right, and `va_arg` inside the user function is right (`sum` in
`20_stdarg.c` is correct), so the packed frame that the user function creates does not match the `va_list` that libc
reads.

## 20_stdarg

Opts: -O0 -O1
Reduced: `reduced/va_int.c`.
Stage: va.rux, as in `va_int`.

## 33_vfprintf_wrap

Opts: -O0 -O1
Reduced: `reduced/va_int.c` (a `vfprintf` wrapper with `%s` and `%d` crashes the same way).
Stage: va.rux, as in `va_int`.

## isnan_macro

Opts: -O0 -O1
Reduced: the program itself (`reduced/isnan_macro.c`).
Stage: pp. The `isnan` macro of `math.h` is not expanded, so `meta` finds an undefined name and refuses with exit 3
(the refusal is silent). `math.h` is in the supported list of `rux/ccdriver/README.md`.

## 17_math

Opts: -O0 -O1
Reduced: `reduced/isnan_macro.c`.
Stage: pp, as in `isnan_macro`. The rest of `17_math.c` (cbrt, round, hypot, sin, pow) is correct.

## limits_macro

Opts: -O0 -O1
Reduced: the program itself (`reduced/limits_macro.c`).
Stage: pp. `limits.h` is not in the supported header list, and its macros (`LONG_MIN`, `ULONG_MAX`, `INT_MAX`) are dropped
without an error; `meta` then refuses with exit 3. The refusal should name the header.

## 16_stdint

Opts: -O0 -O1
Reduced: `reduced/limits_macro.c`.
Stage: pp, as in `limits_macro`.

## float_macro

Opts: -O0 -O1
Reduced: the program itself (`reduced/float_macro.c`).
Stage: pp. `float.h` is not supported and its macros are dropped, as in `limits_macro`.

## 38_float_special

Opts: -O0 -O1
Reduced: `reduced/float_macro.c`.
Stage: pp, as in `float_macro`.

## vla

Opts: -O0 -O1
Reduced: the program itself (`reduced/vla.c`).
Stage: lower. A variable length array (`int a[n]`) is refused with exit 3. This is C99 and not in the supported subset.

## 39_vla_const

Opts: -O0 -O1
Reduced: `reduced/vla.c`.
Stage: lower, as in `vla`. The `const volatile` part of the program is correct (it prints 4).
