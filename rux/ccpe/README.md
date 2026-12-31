# ccpe: FTLC's PE writer for x86-64 Windows, in Rux

`ccpe.rux` (with `parts/`) is `write_pe` in FTLC 0.4.28 (`src/os/windows/pe.h`, called from `src/os/linux/elf.cpp`
for `FTL_OS_WINDOWS`). It takes the placed image of a program and writes the PE32+ executable that FTLC writes for it:

```
ccpe IMAGE OUT
```

Exit status: 0 done, 1 the image is unreadable or malformed, or the output cannot be written, 2 usage, 4 an arena is
too small or the headers do not fit in the first 4 KiB.

## The image

`IMAGE` is what `write_pe` is given: the sections (addresses are absolute, as `write_pe` takes them), the imports, and
the local symbols. All numbers are little-endian 64-bit; a blob is a 64-bit length and the bytes.

```
"CCPEIMG1"                 8 bytes
image_base                 0x400000 for FTLC's programs
gui                        1 for -mwindows (subsystem 2), 0 for the console (subsystem 3)
code_size                  the code's size (SizeOfCode and the size of .text)
n_sect, then n_sect times  blob name, address, virtual size, flags, blob bytes
                           the sections in order: .text, .rdata, .data (their bytes as the writer has them)
n_lib, then n_lib times    blob dll name, IAT address (absolute), n_names, then n_names blobs (the names, as imported)
n_sym, then n_sym times    text position, blob name (the local symbols of FTLC_SYMS=1)
n_exp, then n_exp times    text position, blob name (the exports: position in .text from its start)
```

The bytes of a section may be padded to a multiple of 512, as they are in a PE file: the padding is zeros in both.

## What the port does

Given the image, `ccpe` writes the same bytes as `write_pe`:

- the DOS header, its stub and message, and `PE\0\0` at 128;
- the COFF header (x86-64, 240-byte optional header, executable, no line or symbol debug flags) with the TimeDateStamp
  set as `write_pe` does: `0x38000000 + FNV-1a(file with the stamp zero) mod 0x30000000` (`parts/out.rux`);
- the PE32+ optional header: entry point and code base at `.text`, the 4 KiB section and 512-byte file alignment, the
  OS and subsystem versions, the stack and heap sizes, and the 16 data directories (import and IAT);
- the `.idata` section (`parts/layout.rux`): one descriptor per library, the DLL name, the hint/name entries at even
  offsets, the lookup table, and the same table copied into the import address table of the input section that holds
  the IAT (`parts/body.rux`);
- the section table and the file offsets (512-byte aligned, `.idata` last);
- the COFF symbol table and its string table for the local symbols (`parts/body.rux`);
- the export directory (`parts/exports.rux`) when there are exports: the directory, the address table, the name
  pointers, the ordinals, and the names sorted as `write_pe` sorts them; the directory's RVA and size go in data
  directory 0.

## What is not ported

- `-g` debug sections: `write_pe` adds one long-named section per debug part (`dwarf_sections`) with `/offset` names in
  the string table. Not ported;
- the placement and relocation that `elf.cpp` does before `write_pe` (the string pool, the globals, the TLS image and the
  import table's own data, which `elf.cpp` lays out): the image gives their result.

## Tests

`check.sh` builds `ccpe.rux` with `ruxc` (verified) and compares it with FTLC's x86-64 Windows cross compiler: each
program of `tests/src` is compiled with `-O0`, `-O3`, `FTLC_SYMS=1 -O0` and `-O0 -mwindows`; `tests/extract.py` reads
each PE file back as an image; `ccpe` must write the same file. Then the bad inputs (no argument, a missing image, a
truncated image).

```
FTLC_X64_WINDOWS=/path/to/cross-x64-windows TMPDIR=/path/to/scratch \
RUL_LANG=/path/to/rul-lang sh rux/ccpe/check.sh
```

`cross-x64-windows` is FTLC 0.4.28 built from its source for `-DFTL_ARCH_X64 -DFTL_OS_WINDOWS` (see
`rux/ccmacho/README.md` for the same build of the Mach-O target). Its binaries are compared with each other, not with
the published `ftlc-x64-windows`, which the build here does not reproduce byte for byte (no runtime memo cache).

`tests/extract.py` is a test tool; the port never reads a PE file.

## Status

The writer is byte-exact for the programs of `tests/src` in the four variants above, with imports from KERNEL32 and
the TLS and data of `big.c`, and exports (`exports.c`). `-g` debug sections are not ported (see above).
