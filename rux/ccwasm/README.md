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
- `src/arch/wasm/codegen.cpp`, integer subset and the `-O0` local assignment:
  `Arg`, `Const`, `Add Sub Mul SDiv UDiv SRem URem And Or Xor Shl Sar Shr
  Rotl Bswap Clz Ctz Popcnt Neg Not`, integer compares, `SExt ZExt Trunc
  SExt8 ZExt8 SExt16 ZExt16`, `Select`, `Copy`, `Load`/`Store` (all integer
  widths and sign forms), `Alloca` frames and prologue/epilogue, `MemCopy`
  (inline up to 64 bytes, otherwise `memory.copy`), direct `Call` to defined
  functions and imports, and the `__ftl_wasm_*` intrinsics
  `memory_size`, `memory_grow`, `heap_base`, `trap`.
- `src/arch/wasm/structure.cpp` and `src/backend/flowgraph.cpp`: RPO,
  dominators, reducible CFG structuring with loops, blocks, if/else,
  br_if, br_table, phi edge copies and switch tables; for irreducible CFGs
  the `dispatch_loop` fallback is used.
- `src/os/wasi/wasm.cpp` `write_module` and entry generation: type/import/
  function/memory/global/export/code/data/custom-name sections, the entry
  `_start` (or `_initialize` for `reactor=1`) calling `__ftl_wasi_init`,
  `main` with the `__ftl_argc`/`__ftl_argv`/`environ` globals and
  `__ftl_exit`, stack/tcb globals, string pooling, global data ordering
  (strings, read-only, writable, TLS, tcb, bss), relocations, and the
  `64`/`4096`-segment data splitting of FTLC.

## What is not ported (exit 3)

- Floating point, SIMD/vector operations, atomics/asm operations, syscalls.
- setjmp/longjmp exception handling.
- Function-pointer tables and dispatcher functions (`dispatch_arg`,
  `fnptr_table`), and host export metadata.
- Optimised codegen (`--O3` currently still uses the `-O0` local assignment):
  address folding, deferred values, `share_locals` slot sharing, stackable
  pending values and tail calls. The produced modules are behaviourally
  equivalent for the subset above, but their bytes and local numbering differ
  from FTLC's `-O3` output.
- For an irreducible CFG the bytes of the structure differ from FTLC's
  `Dispatchers` path (the fallback `dispatch_loop` gives the same behaviour).

## Test and comparison

```sh
RUL_LANG=/path/to/rul-checkout TMPDIR=/tmp sh rux/ccwasm/check.sh
```

`check.sh` builds the program and runs `tests/arith.ir`, `tests/control.ir`,
`tests/memory.ir` and a `--wasm32 -o` case under `node`, checking exit values
and a memory slice (`tests/run.mjs`).

This machine has `node` v22 (a wasm runtime), `wasm-objdump`, `wasm2wat`, and
`wat2wasm`. The available FTLC `build/stage2` is x64-linux only and cannot
emit wasm, so a byte-for-byte comparison against FTLC's wasm output was not
possible here. The module layout and instruction selection in `parts/` follow
the FTLC sources directly; validation is behavioural under node plus
`wasm-objdump` decoding. `node` reports no errors for the test modules.

## Layout

- `ccwasm.rux`: entry point.
- `parts/core.rux`: shared constants, arenas, data strings.
- `parts/base.rux`: buffers, LEB128, type/opcode helpers.
- `parts/struct.rux`: FlowGraph and `structure()`.
- `parts/func.rux`: `FuncGen` (locals, values, calls, events, function body).
- `parts/module.rux`: metadata scan, entry, imports/types, data layout,
  sections, argument handling and output.
- `tests/`: IR inputs, `run.mjs` and `check.sh` (this file's sibling script).
