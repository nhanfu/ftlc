# Faults found while moving the driver to ccasm and ccelf

These were found by running the ccelf and ccdriver checks with `ftlc-rux.sh`
using `rux/ccasm` and `rux/ccelf` instead of `as` and `ld`.

## 1. ccasm rejected `.weak` and `.hidden`

`ccemit` emits

```asm
.weak __dso_handle
.hidden __dso_handle
```

in every module. `ccasm` had no `.weak` or `.hidden` directive and stopped
with status 3 ("directive not supported yet"), so every program failed before
linking.

Fixed in `ccasm`: `.weak` marks a symbol with a new `weak` binding in the
`ccasm 1` text format (`symbol NAME SECTION OFFSET weak ...`), `.hidden` is
accepted and ignored (defined symbols are not put in the dynamic symbol table
anyway), and `.weak` symbols must still be defined in the file like `.globl`
symbols. `ccelf` now parses the `weak` binding and merges weak definitions:
weak plus weak or weak plus strong keeps a single definition, strong overrides
weak, and two strong definitions remain an error.

## 2. ccasm rejected `.comm`

`ccemit` uses `.comm` for the local va_list scratch buffer of a forwarded
`vprintf` (`rux/ccemit/tests/43_vprintf_forward.c`), for example:

```asm
.comm .Lva11, 24, 8
```

`ccasm` refused it with status 3.

Fixed in `ccasm`: `.comm` and `.lcomm` parse `NAME, SIZE[, ALIGN]`, align the
`.bss` offset, reserve `SIZE` zeroed bytes, and define a local `.bss` object
symbol with type 1 and its size (the current output section is unchanged).
The local temporary symbols emitted by `ccemit` therefore link normally.
Coalescing of the same global `.comm` name across several objects is still not
part of the text format (ELF `SHN_COMMON` inputs from `as` are coalesced by
`ccelf`).

## 3. ccasm computed wrong RIP-relative displacements before an immediate

For an instruction with a RIP-relative memory operand followed by an
immediate, such as `movq $48, .Lva11(%rip)`, the processor's RIP is after the
immediate too, so the relocation addend must subtract the immediate size as
well as the 4 displacement bytes. `ccasm` emitted addend 0 instead of -4 (or
the equivalent for the user addend), so `ccelf` wrote a displacement 4 too
large. `rux/ccemit/tests/43_vprintf_forward.c` then segfaulted when the
va_list was written through `.Lva11`.

Fixed in `ccasm`: `rip_imm_fix` subtracts the trailing immediate size from the
RIP-relative reference for the immediate forms of `mov`, `test`, the ALU
instructions, shifts/rotates and `imul`. The ccasm/ccelf output now matches
`as`/`ld` on all 246 pipeline programs in the ccelf check.

## Fixed: "out of space" on large programs

`ccelf` held 8192 symbols for a whole link and 8000 for an object, and every
block label is a symbol, so a few hundred functions passed that. It now holds
262144, finds a symbol by a hash of its name, and reads objects up to 16 MiB.

## Fixed: a libc function had two addresses

Code that takes the address of a libc function gets its PLT entry, while a
static initializer such as `int (*p)(const char *) = atoi;` got the address in
libc, so `p == atoi` was false. `ccelf` now writes the PLT entry into the data
too. Test: `tests/629_libc_fnptr.c`.
