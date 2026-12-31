# ccwasm: FTLC's WebAssembly back end in Rux

`ccwasm.rux` reads FTLC IR text (plain `func` text or the full format with
`; module`, `; global`, `; data`, `; reloc`, `; string` lines) with
`rux/irlib` and writes a WebAssembly module.

```sh
RUL_LANG=/path/to/rul-checkout
TMPDIR=/path/to/scratch \
  "$RUL_LANG/rux/build/ruxc" --lib="$PWD/rux" rux/ccwasm/ccwasm.rux /tmp/ccwasm

/tmp/ccwasm [--wasm32|--wasm64] [--O0|--O3] [-o FILE] < in.ir > out.wasm
```

Default is `--wasm64`, output goes to stdout, and `-o FILE` writes a file.
Exit status: 0 written; 3 valid IR outside the ported subset or malformed
input; 4 an arena limit; 1 read/write error; 2 bad command line.

## What is ported

- IR reading: `rux/irlib` (`ir::read_all`), including the full-format fact
  lines. `rux/irlib` is not modified. `parts/module.rux` scans the `; string`
  and `; reloc` lines from `ir::inb`, because irlib keeps no public accessors
  for those two record types.
- `src/arch/wasm/codegen.cpp` (`parts/func.rux`, `parts/float.rux`,
  `parts/asm.rux`) with the `-O0` local assignment: integer arithmetic,
  compares, extensions, selects, shifts, rotates, byte swap and bit counts;
  all floating point (`FConst` parsed exactly with the local fixed-limb
  `parts/fnum.rux`, f32/f64
  arithmetic, `FNeg FSqrt FRound FAbs FCopySign`, float compares,
  `SIToF UIToF FToSI` with `fp_to_u64`, `FRound32 FExt FTrunc Bitcast`),
  float and integer `Load`/`Store` (all widths and sign forms), `Alloca`
  frames and prologue/epilogue, `MemCopy`, direct `Call` to defined
  functions and imports, `memcpy`/`memmove`/`memset` bulk-call lowering
  (inline moves up to 64 bytes, then `memory.copy`/`memory.fill`), and the
  handwritten runtime bulk functions.
- SIMD (`parts/vec.rux`, FTLC's `FuncGen::vector` and the vector load/store
  path): `V128`/`V2F64` loads and stores, `VConst` 16-byte constants read
  from the global data, zero splats, `F32`/`F64` lane splats, vector
  `Copy`/`Bitcast`, `FAdd FSub FMul FDiv FSqrt` on lanes, prefetch `VMem`
  (no code). A vector value in any other operation is refused. The text has
  no `Splat` lane type: the lane type is the operand's type (FTLC requires
  it to match `mem`), and a `V128` arithmetic result is f32 lanes.
- Structs and arrays: fixed frames, aggregate `Alloca`/`MemCopy`, small
  struct return through the hidden sret pointer, and rep/aggregate moves.
- Function pointers: the `fnptr_table` dispatcher metadata, `call_indirect`
  through the function table (with the bounds guard and
  `fnptr_unchecked`), table and element sections, `__ftl_fnptr_raw`, and
  the direct dispatcher/switch form. Calls to the Rux lowering's
  `__ftl_fnptr_call<sig>` dispatch on the trailing function id against the
  module's `fnid=`   metadata and call the matching defined function or an external `env`
  import. Function symbol globals used by data relocations or `GlobalAddr`
  resolve to their `fnid` values, and a dispatch with no matching target
  emits an unconditional trap.
- Operand literals: full 64-bit integer constants and float literals passed
  directly as instruction operands (the Rux lowering prints them inline)
  are parsed with wrapping 64-bit arithmetic; float literals get an `f64`
  argument type when recording an undefined function's signature.
- Memory and globals: `GlobalAddr`/`StrAddr`, read-only/writable/TLS
  globals, tcb, bss ordering, global and string relocations (including
  signed addends and deduplicated strings), data segment splitting. A
  metadata global with no `; data` record is treated as a zero-initialised
  BSS object even when the ccdriver meta line says `zero=0` (as its meta
  text always does), so zero globals never overlap following data.
- `Syscall` asm operations that FTLC's wasm backend implements:
  `Trap Pause Mfence Barrier FrameAddr ThreadPtr ReturnAddr AtomicLoad
  Store Xchg Xadd Cas And Or Xor Nand Cas16` (the wasm backend lowers
  these without atomic instructions, as FTLC does), plus the Rux lowering's
  volatile 64-bit accesses `Syscall 0, addr` (load) and
  `Syscall 0, addr, value` (store).
- Imports: undefined `__wasi_*` functions map to
  `wasi_snapshot_preview1` with the prefix stripped, and other undefined
  functions map to the `env` host module with their own name. The
  `__ftl_wasm_*` intrinsics `memory_size`, `memory_grow`, `heap_base` and
  `trap` are lowered inline.
- `src/arch/wasm/structure.cpp` and `src/backend/flowgraph.cpp`: RPO,
  dominators, reducible CFG structuring with loops, blocks, if/else,
  br_if, br_table, phi edge copies and switch tables (including the
  zero-case switch as a branch); for irreducible CFGs the
  `dispatch_loop` fallback is used. A switch whose cases are unsorted,
  overlap, or wrap (negative i32 cases printed as their unsigned bit
  patterns) uses a compare/branch chain instead of a huge `br_table`.
- setjmp/longjmp (`parts/setjmp.rux`, `parts/struct.rux`): FTLC's
  `structure_setjmp` dispatch loop with a state after each setjmp call, the
  `longjmp_catcher` (a `try_table` catching the `jmp_tag` exception, which
  checks the frame and function of the environment, restores the stack
  pointer and state, copies the value into the setjmp result and re-enters
  the dispatch), `record_setjmp`, the `__ftl_wasm_longjmp` intrinsic, the
  tag section, and the entry's catch that traps on an escaped longjmp. The
  C front end spells the call `_setjmp` and sends no setjmp facts, so a call
  to an undefined `setjmp`, `sigsetjmp` or `_setjmp` is recognised by name
  (it returns 0, as FTLC's runtime does) and an undefined `longjmp` call
  lowers to the same store-and-throw, with `max(value, 1)`. A user-defined
  function named `setjmp` (no runtime flag) is refused.
- `src/os/wasi/wasm.cpp` `write_module` and entry generation: type/import/
  function/table/memory/global/export/element/code/data/custom-name
  sections, the entry `_start` (or `_initialize` for `reactor=1`) calling
  `__ftl_wasi_init`, `main` with the `__ftl_argc`/`__ftl_argv`/`environ`
  globals and `__ftl_exit`, stack/tcb globals, string pooling, global data
  ordering, relocations, and the `64`/`4096`-segment data splitting of FTLC.

## What is not ported (exit 3)

- Vector operations outside FTLC's simd128 forms: `VOp`, `VLane`, `VPack`,
  `VSad`, `VToInt`, `GOp`, non-prefetch `VMem`, vector arithmetic other than
  the ones listed above, vector calls, selects and compares, and 256- and
  512-bit types. Each is refused with exit 3 (FTLC's wasm back end has no
  form for them either).
- A real system-call `Syscall` asm op, and asm operations FTLC's wasm
  backend itself rejects.
- Custom host export metadata and custom `host_imports` module/name
  metadata (the full IR text does not carry them); the WASI imports are
  matched by their `__wasi_` name prefix as FTLC's `host_import` does.
- Optimised codegen (`--O3` still uses the `-O0` local assignment):
  address folding, deferred values, `share_locals` slot sharing, stackable
  pending values and tail calls. The produced modules are behaviourally
  equivalent for the subset above, but their bytes and local numbering
  differ from FTLC's `-O3` output.
- For an irreducible CFG the bytes of the structure differ from FTLC's
  `Dispatchers` path (the fallback `dispatch_loop` gives the same behaviour).

## Running C programs through the Rux front end

`c2wasm.sh` compiles a C source file through the Rux front end (pp, pf,
meta and the ccsema lowering) and then feeds the IR and metadata to
`ccwasm`:

```sh
RUL_LANG=/path/to/rul-checkout TMPDIR=/tmp \
  sh rux/ccwasm/c2wasm.sh [--wasm32] [-o out.wasm] source.c
```

`wasmrt.c` is compiled in the same translation unit after a `#line 1`
directive so `__LINE__`/`__FILE__` keep the source's numbering. It
provides the printf family (`printf`, `fprintf`, `sprintf`, `snprintf`,
the `v*` forms, `__rux_printf`) using exact double-to-decimal conversion,
two-digit `%e` exponents and the usual alternate-form rules, plus the
WASI `__wasi_fd_write`/`__wasi_proc_exit` output imports. It defines the
`__ftl_argc`/`__ftl_argv`/`environ` startup and `__ftl_exit` entry exit,
keeps `stdin`/`stdout`/`stderr`, and runs `atexit`/`__cxa_atexit`
handlers on exit. It also provides `qsort`/`bsearch` so their C
comparator callbacks stay inside wasm. Other libc calls
(string/memory/ctype, allocation, file streams, scanf, conversion, math,
fnmatch, strftime, ...) are imported from the host `env` module;
`tests/run.mjs` implements that module for node and the WASI imports.

The pf helper functions keep their fixed signatures and call
`__rux_printf`, so arguments with side effects are evaluated in the same
right-to-left order as the native build; remaining `printf` uses (dynamic
format strings) are rewritten to `__rux_printf`.

`check_c.sh` runs the 102 single-file `rux/ccdriver/tests/*.c` programs and
the regression programs in `rux/ccwasm/tests/c/*.c` through this pipeline,
executes them under node, and compares stdout and exit status with the
native FTLC build:

```sh
RUL_LANG=/path/to/rul-checkout TMPDIR=/tmp sh rux/ccwasm/check_c.sh
RUL_LANG=/path/to/rul-checkout TMPDIR=/tmp sh rux/ccwasm/check_c.sh --wasm32
```

All 109 pass for both wasm64 and wasm32 (the corpus now includes the setjmp programs).

## Test and comparison

```sh
RUL_LANG=/path/to/rul-checkout TMPDIR=/tmp sh rux/ccwasm/check.sh
```

`check.sh` builds the program and runs `tests/arith.ir`, `tests/control.ir`,
`tests/memory.ir`, `tests/float.ir`, `tests/float_plain.ir`,
`tests/fnptr.ir`, `tests/bulk.ir`, `tests/struct.ir`,
`tests/literals.ir`, `tests/fnptr_lower.ir`, `tests/volatile.ir`,
`tests/switch_span.ir`, `tests/global_zero_meta.ir` and a `--wasm32 -o`
case under `node`, checking exit values and a memory slice
(`tests/run.mjs`); it then runs `check_c.sh` on the C corpus.

Comparison with FTLC was also done by building the experimental wasm
back end from the FTLC sources with `stage2` (`-DFTL_ARCH_WASM64
-DFTL_OS_WASI` and the wasm32 pair) and a full-IR harness that runs FTLC's
own `IR::optimize` then prints the `IRREF_FULL=1` text. On 19 C programs
covering arithmetic, loops, switch ranges, globals/strings/relocations,
TLS, structs, arrays, floats and math, bit operations, recursion,
pointers, `memcpy`/`memmove`/`memset`, `printf`/`puts`/`snprintf`
(`__wasi_fd_write` output), `main(argc, argv)`, and function-pointer
tables (including a dispatcher with comma-containing template names), the
`-O0` output was byte-for-byte identical to FTLC's wasm module for both
wasm64 and wasm32 (19/19 each). At `-O3` all 19 modules compiled and
produced the same exit status and output under `node` (module bytes differ
because the optimised codegen is not ported). The 105 single-file C corpus
programs (all using the Rux front end and the runtime above) also match
the native FTLC build's stdout and exit status under node for both
architectures. A wider sweep of 501 C inputs from `rux/ccsema/corpus`,
`rux/ccsema/lower/tests` and `rux/cctests/progs` matches the native build
on 491; the rest are 5 the native build also rejects, 2 setjmp/longjmp
programs (ported since: see the setjmp entry above; this sweep was not
re-run), and 3 undefined-behaviour programs (two read uninitialised
locals and one traps on signed integer division overflow).

The node tests use the machine's `node` v22 wasm runtime, `wasm-objdump`,
`wasm2wat`, and `wat2wasm`.

## Layout

- `ccwasm.rux`: entry point.
- `c2wasm.sh`: compile a C file with the Rux front end plus `wasmrt.c` and
  run `ccwasm` (or emit the combined IR with an `.ir` output name).
- `wasmrt.c`: C runtime for the C-to-wasm pipeline (output, startup and
  qsort/bsearch).
- `parts/core.rux`: shared constants, arenas, data strings.
- `parts/base.rux`: buffers, LEB128, type/opcode helpers.
- `parts/struct.rux`: FlowGraph and `structure()`.
- `parts/func.rux`: `FuncGen` (locals, values, calls, events, function body).
- `parts/float.rux`: floating-point constants, arithmetic, compares and
  conversions.
- `parts/asm.rux`: Syscall asm operations and bulk memory call lowering.
- `parts/fnum.rux`: exact fixed-limb floating literal parser.
- `parts/module.rux`: metadata scan, entry, imports/types, function tables,
  data layout, sections, argument handling and output.
- `parts/vec.rux`: the simd128 subset (vector operations).
- `tests/`: IR inputs, `run.mjs` and the check scripts. `tests/vector.ir`
  covers every accepted vector form; `tests/vector_refuse/*.ir` and
  `tests/setjmp_refuse/*.ir` are refused with exit 3 (`control_ok.ir` is the
  accepted vector shape); `tests/setjmp.ir` covers setjmp, longjmp through a
  frame that rethrows, and the resume value.
