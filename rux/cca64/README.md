# cca64: AArch64 code from FTLC's IR, in Rux

`cca64.rux` reads FTLC's IR text in the full format (with `; global`, `; data`, `; reloc` and `; string` lines) with
`rux/irlib` and writes AArch64 GNU assembly for Linux. Cloud work, branch `claude/ftlc-port-cloud-a64`.

This is a small code generator that follows the instruction choices of `src/arch/a64/codegen.cpp`. It is **not** a
line-by-line port of it: every IR value lives in a stack slot, and there is no register allocator, operand folding,
tail call or debug information. So its output is checked by behaviour, not byte for byte.

## Build and run

```sh
"$RUL_LANG"/rux/build/ruxc --lib="$PWD/rux" rux/cca64/cca64.rux /tmp/cca64
/tmp/cca64 < IR.txt > out.s
aarch64-linux-gnu-gcc -no-pie out.s -o prog
qemu-aarch64 -L /usr/aarch64-linux-gnu ./prog
```

Exit status: 0 written; 3 input outside the supported subset; 4 a table limit; 1 a write error.

The object's `main` is called by the C library's start-up; it calls the program's `main` and then FTLC's
`__ftl_exit`. All other symbols are local (`F.name` functions, `G.n` globals, `S.n` strings).

## The check

The check needs two reference programs built from this tree, with GCC 14 or later (Ubuntu 24.04: `g++-14`), plus
`gcc-aarch64-linux-gnu` and `qemu-user`. From the repository root:

```sh
B=/tmp/ftlcb; mkdir -p $B/gen-a64
g++-14 -std=c++23 -O1 -w src/tools/mkembed.cpp -o $B/mkembed && $B/mkembed src $B/gen-a64 a64-linux
D="-DFTL_ARCH_A64 -DFTL_OS_LINUX -Isrc -I$B/gen-a64"
g++-14 -std=c++23 -O1 -w $D src/tools/mkimage.cpp -o $B/mkimage-a64
$B/mkimage-a64 $B/gen-a64/libimage.bin $B/gen-a64/libimage_embed.cpp
g++-14 -std=c++23 -O1 -w $D src/unity.cpp -o $B/cross-a64 -lpthread
g++-14 -std=c++23 -O1 -w $D -Isrc/front -Isrc/support -iquote src -Irux/ccir-ref rux/cca64/ref/irref.cpp -o $B/irref-a64 -lpthread
IRREF=$B/irref-a64 FTLC_A64=$B/cross-a64 RUL_LANG=/path/to/rul-lang sh rux/cca64/check.sh [-O2] [FILE.c...]
```

`ref/irref.cpp` is `rux/ccir-ref/irpass_ref.cpp` brought up to this tree's sources (FTLC 0.5.5). With `CCA64_IR=1`
it runs FTLC's own `optimize()` and prints the module the back end receives.

## Status (2026-12-31)

The 259 programs of `rux/ccemit/tests`, `rux/ccdriver/tests`, `rux/cctests` and `rux/cca64/tests`, compared with
FTLC's own AArch64 build on exit status and stdout under `qemu-aarch64`:

| level | pass | not passing |
|---|---|---|
| `-O0` | 259 | none |
| `-O1`, `-O2`, `-O3` | 258 | 1, the `irlib` fault below |

Vector values (`v128`, `v2f64`) are done: the `VOp` forms of `src/arch/a64/neon_form.h`, the integer and floating
point lane operations, splats, constants and lane moves. The instructions are written as `.inst` words built the way
`a64_asm.h` builds them. `tests/` holds two programs that make FTLC vectorize; `check.sh` runs `ccemit/tests` when
no file is named, so name them: `sh rux/cca64/check.sh -O3 rux/cca64/tests/*.c`. Vector forms that no program
here reaches are untested.

## Not done

- `v256` and wider, and vector arguments passed on the stack: exit 3. FTLC does not use `v256` for AArch64.
- `sigsetjmp`, threads (`__ftl_clone`), signal trampolines and the vDSO call: those runtime functions are written as
  `brk`, so a program that reaches them stops. `setjmp` and `longjmp` are done.
- Register allocation and the folds of `codegen.cpp`.
- `ccdriver/tests/60_float_prec.c` above `-O0` fails to link: `rux/irlib` reads the operand `inf@%n` of a call as
  part of the callee name.
