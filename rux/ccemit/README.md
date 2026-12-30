# ccemit: a small x86-64 code generator for FTLC's IR

`ccemit` reads the IR text of `rux/irlib` (`ir::read_all`) on stdin and writes
x86-64 AT&T assembly on stdout. It is a simple code generator of its own: every
IR value lives in a stack slot, there is no register allocation, and calls use
the System V integer ABI.

## Build and run

From the repository root:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-cg1
"$RUL_LANG/rux/build/ruxc" --lib="$PWD/rux" rux/ccemit/ccemit.rux /tmp/ccemit
/tmp/ccemit < IR.txt > out.s
```

Exit status: `0` assembly written; `3` unsupported or malformed IR (nothing is
written, because the module is validated before emission); `4` an arena is too
small; `1` an output write failed.

`check.sh` builds the program, lowers every `tests/*.c` with `lower-ref`, emits,
assembles with `as`, links with `ld`, `start.s` and the C library, runs the
result, and compares its exit status and stdout with the program built by the
FTLC reference binary:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-cg1 \
sh rux/ccemit/check.sh
```

`start.s` calls `exit` instead of making the exit syscall, so the C library
flushes buffered output before the process exits. Linking uses
`-dynamic-linker /lib64/ld-linux-x86-64.so.2` and `-lc`.

## What works

- Functions, blocks, labels, and direct calls between functions in the module.
- Constants in operands and, from the full format, `Const` instructions.
- `Ret` (void and integer results) and `Br`, `CondBr`, `Switch` with integer
  singleton cases and ranges.
- Integer arithmetic at widths 8, 16, 32, 64: `Add`, `Sub`, `Mul`, `SDiv`,
  `UDiv`, `SRem`, `URem`, `And`, `Or`, `Xor`, `Shl`, `Sar`, `Shr`, `Neg`, `Not`.
- Integer comparisons at every width: `Eq`, `Ne`, `Slt`, `Sle`, `Sgt`, `Sge`,
  `Ult`, `Ule`, `Ugt`, `Uge`.
- Casts and extension/truncation: `SExt`, `ZExt`, `Trunc`, `SExt8`, `ZExt8`,
  `SExt16`, `ZExt16`.
- Local memory: `Alloca` (sizes allocated in the frame), `Load` and `Store` at
  byte, halfword, word and quadword widths, with signed and unsigned loads.
- `Arg` and `Call` with up to six integer arguments, following the System V
  register order `rdi, rsi, rdx, rcx, r8, r9`; integer results in `rax`.
  Direct calls to names not defined in the module are allowed too (for the C
  library: `putchar`, `abs`, `exit`, ...); they are resolved by the linker.
  For an internal call the argument count must match the definition.
- `Copy` and `Select` (both are simple to handle and are accepted).
- Stack frames are 16-byte aligned at calls; `%rbp` is the only preserved
  register used.

## What does not work (exits 3)

- Floating point and vector types or operations (`FConst`, `FAdd`, `FRound`,
  vector ops, `Splat`, `VConst`, `VOp`, `VMem`, ...).
- Globals and strings: `GlobalAddr`, `StrAddr`, and modules with data sections.
- `Phi`, `Syscall`, `MemCopy`, `Unreachable`, `Ovf`, `GOp`, `Bitcast`, `MulHS`,
  `MulHU`, `Rotl`, `Bswap`, `Clz`, `Ctz`, `Popcnt`, and all other unlisted ops.
- Calls with more than six arguments, variadic calls, and functions with more
  than six parameters.
- `Alloca` with a non-positive size.
- `Null` operands.
- Function names that are not plain C-like identifiers (`[A-Za-z_][A-Za-z0-9_]*`).
- This is not an optimizing compiler: it does not allocate registers, fold
  constants, eliminate branches, or initialize `Alloca` memory.
