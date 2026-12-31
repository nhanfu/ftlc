# ccmacho: FTLC's Mach-O executable writer for arm64 macOS, in Rux

`ccmacho.rux` (with `parts/`) is the file-writing half of `write_executable` in FTLC 0.4.28
(`src/os/macos/macho.cpp`). It takes the placed image of a program and writes the Mach-O executable that FTLC writes
for it, code signature included:

```
ccmacho IMAGE OUT
```

`OUT` gets the file name of its last path part as the identifier of the code signature, as FTLC does. Exit status: 0
done, 1 the image is unreadable or malformed, or the output cannot be written, 2 usage, 4 the input is larger than the
arena, or the load commands do not fit in the first page.

## The image

`IMAGE` is what `write_executable` is given after the code is placed and relocated. All numbers are little-endian
64-bit unless stated; a blob is a 64-bit length and the bytes.

```
"CCMACHO1"                      8 bytes
code_align                      power of two, 1 to 4096 (the alignment of __text)
blob code                       __text: the code, relocations applied
blob ro                         __const of __TEXT, after the stubs: strings and read-only globals
blob con                        __const of __DATA_CONST after the GOT slots (the writer adds the zeros of the GOT)
blob data                       __data of __DATA: the data, the TLS image and the TCB, as placed
bss_size                        __bss, after __data
n_ptr, then n_ptr values        the addresses of the rebase pointers, ascending
n_lib, then n_lib blobs         the libraries: a path (with a slash), or a framework name X (without one, written
                                as /System/Library/Frameworks/X.framework/X); library 1 is the first, the default one
n_imp, then n_imp records       the imports: library (1-based), blob symbol name (with the leading _)
n_loc, then n_loc records       the local symbols (FTLC_SYMS=1 or -g): section number, address, blob name
n_exp, then n_exp records       the exports: position in __text (from its start), blob name (without the leading _)
```

The section numbers of the local symbols are those of the image's sections in order: 1 `__text`, 2 `__stubs`,
3 `__const` of `__TEXT`, 4 `__const` of `__DATA_CONST`, 5 `__data`, 6 `__bss`.

## What the port does

Given the image, `ccmacho` writes the same bytes as `write_executable`:

- the layout: 4 KiB headers, `__text` after them, the stubs (`adrp x16`, `ldr x16`, `br x16` per import, with the
  page of the GOT slot), `__const`, the GOT, `__data`, `__bss`, all on 16 KiB pages;
- the segments and sections of `__PAGEZERO`, `__TEXT`, `__DATA_CONST`, `__DATA`, `__LINKEDIT`;
- the rebase opcodes (`parts/link.rux`), the bind opcodes of the imports into the GOT, the export trie
  (`parts/exports.rux`, sorted by name, with the dyld info words of the exports), the symbol and string tables
  (local symbols, then the imports);
- the load commands (`parts/lc.rux`): dyld info, symtab, dysymtab, dyld, UUID, build version (macOS 11, SDK 14), entry
  point, the dylibs (frameworks by their framework path), and the code signature;
- the ad-hoc code signature (`parts/sign.rux`): the SHA-256 of each 4 KiB page, the UUID of those hashes (RFC 4122
  version and variant bits), and the SuperBlob with its CodeDirectory. SHA-256 is in `parts/sha.rux`.

## What is not ported

These are the steps of `write_executable` and `dwarf_sections` that come before the file is laid out. Their results
are the image, so `ccmacho` does not do them:

- relocations: `A64Call26`, `A64AdrPage21`, `A64Lo12`, `A64MovTpOff32`, `A64MovAbs32` patch the code in FTLC;
- placement: the string pool, the read-only and constant globals, the order of the globals in `__data` and `__bss`,
  the TLS image and TCB, and the pointers (`pointer()`), which become the rebase list;
- `-g` debug information: the `__DWARF` segment and its sections (`dwarf_sections`);
- the checks of the TLS alignment (more than 4096 bytes) and of the 4 GiB range of the stubs (the stub adrp is limited
  to +-4 GiB and an error is set outside it).

## Tests

`check.sh` builds `ccmacho.rux` with `ruxc` (verified, no `--allow-unverified`) and compares it with FTLC's arm64 macOS
cross compiler: each program of `tests/src` is compiled with `-O0`, `-O3` and `FTLC_SYMS=1 -O0`, `tests/extract.py`
reads each Mach-O back as an image, and `ccmacho` must write the same file. Then the bad inputs (no argument, a
missing image, a truncated image).

```
FTLC_A64_MACOS=/path/to/cross-a64-macos TMPDIR=/path/to/scratch \
RUL_LANG=/path/to/rul-lang sh rux/ccmacho/check.sh
```

`cross-a64-macos` is FTLC 0.4.28 built from its source as the cross compiler for `-DFTL_ARCH_A64 -DFTL_OS_MACOS`
(`docs/build.md`: `build/stage2 ... src/unity.cpp -static -o build/cross-a64-macos`, with `build/mkembed` and
`mkimage` for the target). The build here omits the runtime memo cache (`rtmemo.inc`), so its binaries are not the
published `ftlc-a64-macos` (its SHA-256 differs); the tests compare against this build, not against the published one.

The image of `extract.py` is a test tool. The port never reads a Mach-O.

## Status

The writer is byte-exact for the programs of `tests/src` (`ret7`, `hello` with imports and data, a larger program
with many functions, globals, TLS, and multi-page signatures, and `exports.c` with `export_name` functions whose names
share prefixes). It is not yet the whole `write_executable`: see "What is
not ported".
