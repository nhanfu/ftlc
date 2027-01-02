# ccemit: a small x86-64 code generator for FTLC's IR

`ccemit` reads the IR text of `rux/irlib` (`ir::read_all`) on stdin and writes
x86-64 AT&T assembly on stdout. By default (the `-O0` path) every IR value lives
in a stack slot. With `--regalloc` (the `-O1` path in `rux/ccdriver`) integer
values are assigned by a linear scan to callee-saved (`rbx`, `r12`-`r15`) and
caller-saved (`r8`, `r9`, `r10`) registers, with block-level CFG liveness
extending intervals over loops and backward edges. Calls use the System V ABI
for integer and floating-point values. Floating constants are read with
`ccast/fnum` (exact decimal/binary conversion).

## Build and run

From the repository root:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-cg1
"$RUL_LANG/rux/build/ruxc" --lib="$PWD/rux" rux/ccemit/ccemit.rux /tmp/ccemit
/tmp/ccemit < IR.txt > out.s
/tmp/ccemit --regalloc < IR.txt > out.s
```

Exit status: `0` assembly written; `3` unsupported or malformed IR (nothing is
written, because the module is validated before emission); `4` an arena is too
small; `1` an output write failed.

## Modules

The compiler is split into Rux modules under `parts/`; `ccemit.rux` is a thin
program over the module `parts.core`. `core` owns the shared arenas, `data d0`
and `run_program`, and passes the arenas to the other modules as region
parameters. Module dependencies point one way:

| module | contents | uses |
|---|---|---|
| `defs` | shared constants | - |
| `out` | output buffer, labels, register and number text, item helpers | `defs` |
| `base` | type and operand helpers, `load_op`, extension and value accessors, `find_blk_k`, `do_disp_load` | `defs`, `out` |
| `meta` | metadata parsing and emission, hex and name helpers | `defs`, `out`, `base` |
| `liveness` | block-level CFG liveness bitsets | `defs`, `out`, `base` |
| `regalloc` | linear-scan register allocation | `defs`, `out`, `base`, `liveness` |
| `slots` | stack slots: values whose live ranges do not overlap share one | `defs`, `out` |
| `scan` | validation, local value numbering, address folding and per-function preprocessing | `defs`, `out`, `base`, `meta`, `regalloc`, `slots` |
| `fp` | floating constants, arithmetic, conversions and comparisons | `defs`, `out`, `base`, `meta` |
| `ops` | opcode and instruction emission, immediate and peephole helpers | `defs`, `out`, `base`, `fp` |
| `abi` | System V arguments, calls, returns, function pointers and `va_list` wrapping | `defs`, `out`, `base`, `meta`, `scan`, `fp`, `regalloc` |
| `branch` | branches, compare-branch folding, Phi-edge copies and fallthrough branch layout | `defs`, `out`, `base`, `fp`, `ops`, `abi` |
| `emit` | functions, blocks and instruction dispatch | `defs`, `out`, `base`, `fp`, `ops`, `abi`, `branch`, `regalloc` |
| `core` | arenas, `data d0` and `run_program` | all of the above |

The functions that formed cycles between the old part files were moved to
lower modules: type/fold helpers, `zero_extend_bits`, `sign_extend_bits`,
`norm_rax`, `find_blk_k` and `do_disp_load` to `base`; the hex-name helpers
and `find_fn_by_hex` to `meta`; `emit_restore_callee` to `abi`; the
compare-branch folding helpers to `emit`; and the immediate/peephole helpers
to `ops`. Every module also has a copy of `data d0` so the key offsets its own
code uses exist in the data segment. Each module proves on its own; the
assembly emitted for every test is byte for byte identical to the pre-split
program.

The input may be the plain IR text or the full format (`IRREF_FULL=1`) with
`; global`, `; data`, `; reloc` and `; string` lines. The full-format lines are
also read directly from the parsed input text, since globals and strings are
addressable only through that metadata.

`check.sh` builds the program, lowers every `tests/*.c` with `lower-ref`, emits
at `-O0` and with `--regalloc` (`-O1`), assembles with `as`, links with `ld`,
`start.s` and the C library, runs the result, and compares its exit status and
stdout with the program built by the FTLC reference binary. The metadata for
the full format (globals, strings and function-pointer ids) comes from
`rux/pp` and `rux/ccdriver/meta.rux` on the same source; if that parse fails it
falls back to the metadata lines of `irpass-ref --before`. A program that calls
through a function pointer is lowered by the Rux front end (`ccdriver/pf.rux`
and `ccsema/lower`) in place of `lower-ref`, because the ids such a pointer
holds must be the ones that metadata names:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-cg1 \
sh rux/ccemit/check.sh
```

`tests/ir/*.ir` are IR programs that the C tests cannot produce (vector values
in given address shapes). Each exits 0 when the emitted code is right.

`start.s` calls `exit` instead of making the exit syscall, so the C library
flushes buffered output before the process exits. Linking uses
`-dynamic-linker /lib64/ld-linux-x86-64.so.2` and `-lc`. The function text is
always the one from `lower-ref`; the metadata is the full-format line set for
that same source. Last run: 86 passed, 0 failed.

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
- `Arg` and `Call` follow the System V ABI: integer arguments use
  `rdi, rsi, rdx, rcx, r8, r9`, floating-point arguments use `xmm0`..`xmm7`
  independently, and further arguments are passed on the stack in 8-byte
  slots. `%al` is set to the number of vector registers used for variadic
  calls. Integer results are in `rax`, `f64` results in `xmm0`, and `f32`
  results in the low bits of `xmm0` (widened to double in its slot).
  Direct calls to names not defined in the module are allowed too (for the C
  library: `putchar`, `abs`, `exit`, `printf`, ...); they are resolved by the
  linker. For an internal call the argument count must match the definition.
- Floating point: `FConst` and float-typed `Const`, `FAdd`, `FSub`, `FMul`,
  `FDiv`, `FNeg`, `FSqrt`, comparisons `FEq`/`FNe`/`FLt`/`FLe`/`FGt`/`FGe`,
  conversions `SIToF`, `UIToF`, `FToSI`, `FRound32`, `FExt`, `FTrunc`, and
  `Load`/`Store` of `f32` and `f64`. `f32` IR values are carried as double
  values rounded to binary32; conversion to the single format happens at
  memory and ABI boundaries.
- Globals and strings: `GlobalAddr` and `StrAddr` against the declarations of
  the full format; defined globals (everything except `undef=1` externs and the
  runtime dummy globals 0..6) get `.data`/`.bss` sections with their initializer
  bytes and `.quad` relocations even when no function in this unit references
  them, so an `extern` declaration in another object links. Referenced strings
  get `.rodata` bytes with a terminating zero. Undefined extern declarations
  are left for the linker. Entries with TLS or lazy-guard flags are refused.
- Symbol visibility: a global with `local=1` and a static function marked by
  `fsig=<hexname>:z` metadata are emitted without `.globl`, so colliding
  `static` names in different objects stay local.
- `MemCopy` (inline `rep movsb`), `Copy`, `Select`, and `Phi` (lowered to
  predecessor-edge copies, with parallel-move ordering for cycles).
- With `--regalloc`, local value numbering removes duplicate pure
  expressions, and scaled `base + sext(index) * scale` address chains fold
  into indexed loads/stores (including defined global symbols as a base).
- `Syscall` of the form `Syscall 0, addr` and `Syscall 0, addr, value`, the
  volatile 64-bit load/store pattern the lowering emits (other syscalls are
  refused).
- Calls to `@printf` use the literal format string (through its `StrAddr`) to
  choose integer vs floating-point argument registers for bare numeric
  constants, and `%al` is set to the number of vector registers used.
- External function declarations with floating-point parameters are supplied
  by the driver as `fsig=<hex name>:<type codes>` module metadata (codes
  `d`=double, `s`=float, `i`=integer/pointer, and a leading `p` for the hidden
  struct-return pointer), so bare numeric literal arguments to calls such as
  `sqrt(2.0)` or `pow(2.0, 3.0)` are passed in `xmm` registers at the right
  width.
- Calls to the lowering's `__ftl_fnptr_call<sig>` names without a definition
  are dispatched by comparing the trailing function id against the
  `fnid=<id>:<hex name>:<hex key>` metadata tokens on the `; module` line and
  calling the matching defined function, or the named external symbol when the
  function is only declared, with the same signature. A value that matches no
  id is called indirectly through its address, so function pointers that came
  from another object or from ccsema's id-to-address conversion work too.
- Branch layout falls through to the next block when one branch target is the
  next emitted block, omitting the redundant `jmp` (and orienting `CondBr`
  with the inverted condition when only the taken target falls through).
- Stack frames are 16-byte aligned at calls; `--regalloc` saves and restores
  the callee-saved registers it uses. At `-O1` single-use integer compares are
  fused into `CondBr`, arithmetic and comparisons use immediate operands when
  possible, and simple results are produced directly in their register.
  `%rbp` is the only preserved register used at `-O0`.

## Fixes from the larger-program tests

- Function-pointer dispatch resolves a metadata name only when both its
  length and its bytes match an IR function name, fixing the prefix match
  where `add` was matched to an earlier `add_pair` (EMIT-BUGS). Dispatch
  labels are keyed by metadata entry index so two ids naming the same
  function cannot emit duplicate labels.
- Function names may contain `.` after the first character, so generated
  wrappers such as `alpha.fnptr.2` and static-local names validate.
- `rux/ccdriver/meta.rux` records the value of a `const int` initialized with
  an integer constant (both local and file scope), so a later array bound such
  as `const int x = 10; int a[x];` is folded by the metadata parser instead of
  being refused (EMIT-BUGS).
- `start.s` initializes `main`'s System V arguments from the kernel entry
  stack: `rdi` = `argc`, `rsi` = `argv`, `rdx` = `envp`. Programs whose
  `main` takes `argc`/`argv` now see 1 and the argument vector instead of
  garbage (EMIT-BUGS).
- Static globals/functions and multi-file symbols: the global metadata key
  `local=1` and static-function markers `fsig=<hex>:z` suppress `.globl`, and
  all defined non-runtime globals are emitted, fixing link failures for
  colliding `static` names and unreferenced exported globals across objects
  (`rux/ccdriver/tests/project_multi`).
- Plain IR operands that are bare numeric tokens carry no type. Comparisons
  with two untyped constants, `CondBr`, `Switch` and `Select` conditions, and
  `SIToF` choose the 64-bit form when the token does not fit in a signed
  32-bit value; `ZExt` of an untyped operand zero-extends the 32-bit value.
  This fixes folded 64-bit comparisons, `long` and unsigned conversions, and
  constant casts at `-O1`.
- External functions returning a struct pass a hidden result pointer as the
  first IR argument; the driver's `fsig` metadata now emits a leading `p`
  code for it so the visible floating-point arguments line up with the
  literal parameters (multi-file struct-return call in `tests/ray`).
- `vprintf`, `vfprintf`, `vsprintf` and `vsnprintf` calls with a packed FTLC
  variadic frame get a real System V `va_list` built in a per-call-site
  buffer, fixing `33_vfprintf_wrap` in `rux/cctests/BUGS.md`. The name check
  recognizes the four wrappers by length (7 to 9) and prefix (`v` plus
  `p`/`f`/`s`).
- Positive integer immediates that fit in 32 bits are loaded with `movl`
  into the destination's 32-bit register (zero-extending), instead of always
  using a 10-byte `movabsq`.
- `check.sh` supplies function-id metadata from `rux/pp` and
  `rux/ccdriver/meta.rux`, and the tests include larger programs for prefix
  function names, function-pointer tables and struct members, struct
  passing/returning, 16 mixed parameters, 64-bit switch cases, `f32`/`f64`
  arithmetic and comparisons, globals with relocations, `const int` array
  bounds, and `argc`/`argv` startup values.
- Larger differential programs in `rux/cctests/progs` (92-97) exercise
  varargs, struct by value, floating point, 64-bit/unsigned arithmetic,
  switch/function pointers and `setjmp`; the small-struct function-pointer
  return call shape is normalized to the hidden sret argument by
  `rux/ccdriver/irfin.rux` before this backend sees it.

## What does not work (exits 3)

- Vector types or operations (`v128`, `v256`, `v512`, `Splat`, `VConst`,
  `VOp`, `VMem` other than a prefetch, ...; the driver's
  `ccfn-scalarize_vectors` rewrites the plain vector moves), and the remaining
  float operations (`FFma`, `FRound`).
- Globals with `tls` or `lazy_guard`, and `GlobalAddr`/`StrAddr` when the input
  does not declare the referenced global/string (plain IR without metadata is
  refused, never guessed).
- `Unreachable`, `Ovf`, `GOp`, `Bitcast`, `Popcnt`, non-volatile `Syscall`s, and all other
  unlisted ops.
- `Alloca` with a non-positive size.
- `Null` operands.
- Function names that are not plain C-like identifiers (`[A-Za-z_][A-Za-z0-9_]*`,
  and generated static-local names such as `x.0` are accepted).
- Apart from the optional `--regalloc` allocation, compare+branch fusion,
  immediates, local value numbering and indexed-address folding, this is not
  an optimizing compiler: it does not fold constants, eliminate branches, or
  initialize `Alloca` memory.
