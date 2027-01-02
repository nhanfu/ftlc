# ccelf: a small ELF64 linker for the Rux pipeline

`ccelf.rux` reads ELF64 relocatable x86-64 objects (the output of `as` on the
assembly from `rux/ccdriver -S`) and the text format written by `rux/ccasm`,
and writes a runnable Linux executable without an external linker:

```
ccelf [-static] [-dynamic-linker PATH] [-o OUT] [-lc] [-lm] [-L DIR] OBJ...
```

* With no referenced undefined symbol it writes a static `ET_EXEC` at
  `0x400000` with `.text`, `.rodata`, `.data` and `.bss` and resolves
  `R_X86_64_64`, `PC32`, `PLT32`, `32`, `32S` and `PC64`.
* Otherwise it writes a non-PIE dynamic executable: `PT_INTERP`,
  `PT_DYNAMIC`, `.dynsym`, `.dynstr`, a SysV `.hash`, `.rela.dyn`, `.plt`,
  `.got` and `DT_NEEDED libc.so.6` (plus `libm.so.6` with `-lm`).
  Functions go through PLT entries with `R_X86_64_GLOB_DAT` GOT slots;
  a PC32 reference to an undefined function that is not a direct call/jmp
  (such as taking the address of `puts`) is also bound to the PLT entry when
  the object marks it as a function (`pc32f` from `ccasm` or `STT_FUNC` in
  ELF input), not turned into a data copy;
  undefined data referenced directly with PC32 gets a `.bss` copy and an
  `R_X86_64_COPY` relocation. `DF_BIND_NOW`/`DF_1_NOW` make the loader bind
  every slot before entry.
* Several objects can be linked; strong global symbols merge, static/local
  symbols stay per object, common symbols are placed in `.bss`.
* `.a` archives are not supported. A path is read directly as an input.
* A path that ends in `.bin` is raw data: its bytes, and one NUL after them,
  become a global object named after the file without `.bin`, in the read-only
  segment after `.rodata`. Each is at most 16 MiB.

The interpreter defaults to `/lib64/ld-linux-x86-64.so.2`; the output entry
is always the symbol `_start`. The output file is created with mode `0755`
(subject to umask); an existing file is truncated in place, so its old mode
is kept. A referenced name that no object defines must be exported by the
system's `libc.so.6`, `libm.so.6` or dynamic loader, unless it is weak.
Exit status is 0 on success, 1 for bad input/undefined symbol/missing
`_start`/I/O, 2 for usage, 3 for TLS or an unsupported relocation, and 4 for
an arena capacity limit.

## Tests

```
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-elf \
sh rux/ccelf/check.sh
```

`check.sh` builds `ccelf` and `ccasm` with `ruxc` (verified, no
`--allow-unverified`), then checks a static link, a static two-object link, a
dynamic program built from `rux/ccdriver -S` assembly (libc functions, PLT,
GOT, COPY for `stdout`/`stderr`), a two-object dynamic program, and ccasm text
objects against `ld` or the expected result. It also assembles every
`rux/ccdriver/tests` and `rux/ccemit/tests` program (including the multi-file
projects, at `-O0` and `-O1`) with `ccasm` and links it with `ccelf` using a
`ccasm`-assembled `start.s`, then checks that exit status, stdout and stderr
match the same program assembled with `as` and linked with `ld`.

## Integration with rux/ccdriver/ftlc-rux.sh

The driver uses `ccasm` and `ccelf` by default with these changes (set
`FTLC_RUX_AS_LD=1` to use host `as`/`ld` for comparison instead). Add the two
programs to `with_prog()`:

```sh
    ccasm) "$action" ccasm "$ROOT/rux/ccasm/ccasm.rux" "$ROOT/rux/ccasm" ;;
    ccelf) "$action" ccelf "$ROOT/rux/ccelf/ccelf.rux" "$ROOT/rux/ccelf" ;;
```

and add them to the `build_parallel` list in `ensure_compiler()`:

```sh
  build_parallel pp pf lower ccemit meta va ccasm ccelf $extra
```

Call `ensure_compiler` before the compile loop (for `.s` inputs) and before
the link loop (for `.o`/`.s` inputs), adding `  ensure_compiler` after
`  compile)` and adding `ensure_compiler` after `: > "$WORK/objects"`.

Replace `as` in `assemble_to_obj()`:

```sh
assemble_to_obj() {
  local src obj
  src=$1
  obj=$2
  "$BUILD/ccasm" < "$src" > "$obj" || return $?
}
```

Replace `as` in `ensure_start()`:

```sh
  START_OBJ="$BUILD/start.o"
  if [ ! -f "$START_OBJ" ] || [ "$ROOT/rux/ccemit/start.s" -nt "$START_OBJ" ]; then
    tmp="$START_OBJ.tmp.$$"
    if ! "$BUILD/ccasm" < "$ROOT/rux/ccemit/start.s" > "$tmp"; then
      rm -f "$tmp"
      exit 2
    fi
    mv "$tmp" "$START_OBJ" || exit 2
  fi
```

Replace the final `ld` line:

```sh
"$BUILD/ccelf" -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o "$OUT" "$@" || exit $?
```

(`ccelf` accepts the driver's `-L DIR`, `-lc` and `-lm` arguments; `.a`
inputs and libraries other than libc/libm still need the unsupported list
below.)

## What is missing

* **TLS**: any TLS relocation (`R_X86_64_TPOFF*`, `TLSGD`, `TLSLD`,
  `DTPMOD*`) is refused with status 3. There is no `PT_TLS` or thread pointer
  setup.
* **PIE / shared objects**: output is always a fixed-address `ET_EXEC` at
  `0x400000`; object files compiled as PIC are only accepted when their
  relocations are in the supported set, and no `ET_DYN` or `-shared` output
  exists.
* **Libraries and archives**: no `.a` reading, no linker scripts, no group
  rescanning, no `-L` search (accepted and ignored), no `-lNAME` other than
  `-lc` and `-lm`; `-lm` only adds `libm.so.6` to `NEEDED`. No versioned
  symbol tables (`DT_VERSYM`/`DT_VERNEED`): symbols are looked up unversioned.
* **COPY sizes**: for an undefined data symbol the local `.bss` size comes
  from the object symbol's `st_size`; when that is 0 (as for `stdout`,
  `stderr`, `stdin` from `as` objects) it defaults to 8 bytes. A libc object
  of another size is not looked up in `libc.so.6`.
* **Relocation coverage**: only the x86-64 relocation types listed above
  and `GOTPCREL`/`GOTPCRELX`/`REX_GOTPCRELX` are handled. `SHT_REL` (no
  addend), dynamic text relocations, `R_X86_64_PC16`/`PC8`, TLS and other
  architecture-specific types are refused. `R_X86_64_32`/`32S` and `PC64`
  have no dynamic form.
* **Output sections and metadata**: no `.symtab`/`.strtab` output, no DWARF
  debug sections, no symbol stripping options (only a minimal section header
  table for the mapped sections). `.eh_frame`, `.note.*`, `.init_array`,
  `.fini_array`, `.preinit_array`, `.ctors`, `.dtors` are not interpreted:
  writeable ones may be placed in `.data` but no dynamic init/fini tags are
  emitted, so constructors/destructors do not run. Non-allocated input
  sections (`.comment`, `.note.GNU-stack`, ...) are ignored. There is no
  `.gnu.hash`, no `DT_RPATH`/`DT_RUNPATH`, no `PT_GNU_RELRO`, no `PT_NOTE`.
* **Lazy binding**: the PLT has no lazy stub and always uses eager
  `GLOB_DAT` binding (`BIND_NOW`). No `DT_JMPREL`/`.rela.plt`.
* **Symbols/entry/options**: entry is fixed to `_start` (no `-e`), strong
  duplicate definitions are an error, weak definitions only replace an
  earlier weak one, and undefined weak symbols are not treated as 0. No
  `--gc-sections`, `-s`, `-r`, `--as-needed`, `-z`, map files or response
  files. Options other than the ones listed above are refused.
* **ccasm text input**: the `ccasm 1` format is understood with `.text`,
  `.rodata`, `.data` and `.bss` sections, symbols with optional type/size,
  and `pc32`/`abs64`/`abs32` relocations. A symbol's binding is `local`,
  `global` or `weak`; weak definitions merge like ELF weak symbols. Since that
  format does not mark
  function references explicitly, a `pc32` in `.text` is treated as a PLT
  function reference only when the immediately preceding byte is `call`
  (`0xe8`) or `jmp` (`0xe9`); otherwise it is treated as a data reference
  needing a COPY symbol. Local ccasm symbols are scoped to their input
  object. `ccasm` now covers the instructions and directives emitted by
  `ccdriver -S` (including `start.s`), but it is not a general assembler:
  outside that set it still refuses unsupported instructions, syntax and
  relocations with status 3 rather than guessing.
* **Limits**: fixed Rux arenas bound each input object to 16 MiB, the output
  `.text`/`.rodata`/`.data` to 16 MiB (raw data is not bounded by `.rodata`'s), 8192 symbols, 16384 relocations, 1024
  PLT entries and 4096 dynamic symbols/GOT slots; alignment above 65536 is
  refused. Output is buffered in 64 KiB pieces; the output path is not
  created through a temporary file and no directory is created.
* **Format details**: only little-endian ELF64 x86-64 objects are accepted;
  `STT_GNU_IFUNC`, `SHN_XINDEX`, `SHT_GROUP`/COMDAT sections and relocations
  against non-allocated sections are not handled.
