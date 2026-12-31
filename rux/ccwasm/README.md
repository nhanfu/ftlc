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
  all floating point (`FConst` parsed exactly with `ccast.fnum`, f32/f64
  arithmetic, `FNeg FSqrt FRound FAbs FCopySign`, float compares,
  `SIToF UIToF FToSI` with `fp_to_u64`, `FRound32 FExt FTrunc Bitcast`),
  float and integer `Load`/`Store` (all widths and sign forms), `Alloca`
  frames and prologue/epilogue, `MemCopy`, direct `Call` to defined
  functions and imports, `memcpy`/`memmove`/`memset` bulk-call lowering
  (inline moves up to 64 bytes, then `memory.copy`/`memory.fill`), and the
  handwritten runtime bulk functions.
- Structs and arrays: fixed frames, aggregate `Alloca`/`MemCopy`, small
  struct return through the hidden sret pointer, and rep/aggregate moves.
- Function pointers: the `fnptr_table` dispatcher metadata, `call_indirect`
  through the function table (with the bounds guard and
  `fnptr_unchecked`), table and element sections, `__ftl_fnptr_raw`, and
  the direct dispatcher/switch form.
- Memory and globals: `GlobalAddr`/`StrAddr`, read-only/writable/TLS
  globals, tcb, bss ordering, global and string relocations (including
  signed addends and deduplicated strings), data segment splitting.
- `Syscall` asm operations that FTLC's wasm backend implements:
  `Trap Pause Mfence Barrier FrameAddr ThreadPtr ReturnAddr AtomicLoad
  Store Xchg Xadd Cas And Or Xor Nand Cas16` (the wasm backend lowers
  these without atomic instructions, as FTLC does).
- WASI imports used for output and runtime (`__wasi_fd_write`,
  `__wasi_proc_exit`, `__wasi_args_*`, etc.) mapped to
  `wasi_snapshot_preview1`, and the `__ftl_wasm_*` intrinsics
  `memory_size`, `memory_grow`, `heap_base`, `trap`.
- `src/arch/wasm/structure.cpp` and `src/backend/flowgraph.cpp`: RPO,
  dominators, reducible CFG structuring with loops, blocks, if/else,
  br_if, br_table, phi edge copies and switch tables (including the
  zero-case switch as a branch); for irreducible CFGs the
  `dispatch_loop` fallback is used.
- `src/os/wasi/wasm.cpp` `write_module` and entry generation: type/import/
  function/table/memory/global/export/element/code/data/custom-name
  sections, the entry `_start` (or `_initialize` for `reactor=1`) calling
  `__ftl_wasi_init`, `main` with the `__ftl_argc`/`__ftl_argv`/`environ`
  globals and `__ftl_exit`, stack/tcb globals, string pooling, global data
  ordering, relocations, and the `64`/`4096`-segment data splitting of FTLC.

## What is not ported (exit 3)

- SIMD/vector operations (`V128`, `V2F64`, `Splat`, `VOp`, `VMem`,
  `VConst`, ...), 256- and 512-bit types.
- A real system-call `Syscall` asm op, and asm operations FTLC's wasm
  backend itself rejects.
- setjmp/longjmp exception handling.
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

## Test and comparison

```sh
RUL_LANG=/path/to/rul-checkout TMPDIR=/tmp sh rux/ccwasm/check.sh
```

`check.sh` builds the program and runs `tests/arith.ir`, `tests/control.ir`,
`tests/memory.ir`, `tests/float.ir`, `tests/float_plain.ir`,
`tests/fnptr.ir`, `tests/bulk.ir`, `tests/struct.ir` and a `--wasm32 -o`
case under `node`, checking exit values and a memory slice
(`tests/run.mjs`).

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
because the optimised codegen is not ported).

The node tests use the machine's `node` v22 wasm runtime, `wasm-objdump`,
`wasm2wat`, and `wat2wasm`.

## Layout

- `ccwasm.rux`: entry point.
- `parts/core.rux`: shared constants, arenas, data strings.
- `parts/base.rux`: buffers, LEB128, type/opcode helpers.
- `parts/struct.rux`: FlowGraph and `structure()`.
- `parts/func.rux`: `FuncGen` (locals, values, calls, events, function body).
- `parts/float.rux`: floating-point constants, arithmetic, compares and
  conversions.
- `parts/asm.rux`: Syscall asm operations and bulk memory call lowering.
- `parts/module.rux`: metadata scan, entry, imports/types, function tables,
  data layout, sections, argument handling and output.
- `tests/`: IR inputs, `run.mjs` and `check.sh` (this file's sibling script).
