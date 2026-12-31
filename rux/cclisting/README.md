# cclisting: the machine code listing of FTLC as a Rux program

`cclisting.rux` is the part of FTLC's `-S` option that writes the listing of the program's functions
(`src/driver/asm_listing.cpp`, `AsmListing::make`). The listing is the assembly text that `ftlc -S` prints, with the
symbols, the labels of the jumps and the operand names that objdump does not give.

```sh
export RUL_LANG=/path/to/rul-lang          # built with bash rux/bootstrap.sh
cclisting < INPUT > LISTING
```

## What the program does not do itself

Rux has no process spawn. The program therefore does not run objdump and does not read the executable: the input
carries the two things that `AsmListing::make` gets from the outside, the bytes of the executable and the output of
`objdump -t -d -w --no-show-raw-insn -M att,suffix` on it. `tests/mkinput.sh` writes an input from an executable.

A jump table lies in the code, so objdump decodes its bytes as instructions, and often no instruction of the dump starts
right after the table. `AsmListing::make` then runs objdump a second time, from the end of the table. This program cannot;
it ends with status 5 and writes the addresses on stderr (`redump 0xSTART 0xSTOP`), the caller adds that dump to the input
(the `R` and `T` lines below) and runs the program again. `mkinput.sh` does this when it is given the built program.

## The input format

The input is a text file, one record per line. The first line is

    asmlisting 1

and every other line starts with a tag letter, a space and the payload, which is the rest of the line (it may be
empty):

| line | payload | meaning |
|---|---|---|
| `H TEXT` | the first line of the listing, without its newline | the header that the listing starts with; FTLC's header is `# FILE: FTLC VERSION -O0, the machine code ...` |
| `N NAME` | a name | a function of the program that the listing shows (a name as FTLC gives it, e.g. `main`); one line per function |
| `E HEX` | the bytes of the executable, two lowercase hex digits per byte | the ELF file; several `E` lines are joined in order. A file of less than 64 bytes ends with status 3 |
| `D TEXT` | one line of the objdump output, verbatim (except that `mkinput.sh` writes `EXE` for the file name on the `file format` line) | the dump: the symbol table (`F` and `O` lines) and the disassembly, in the order objdump prints them |
| `R START STOP` | two addresses, in hexadecimal digits | a second dump starts: `T` lines from `objdump --start-address=START -d ... --stop-address=STOP`. It comes after the last `D` line |
| `T TEXT` | one line of that objdump output | as `D`; only the instruction lines matter |

Lines of any other tag, a `D` line after an `R` line, a `T` line without an `R` line before it, a line without a space after the tag, and an `E` line with an odd number of digits end the
program with status 2. A dump line that is empty is written `D ` (with the space).

Example (abridged):

    asmlisting 1
    H # c1_calls.cpp: FTLC 0.4.28 -O0, the machine code of the program's functions (decoded by objdump; not meant to be re-assembled)
    N main
    N sum
    E 7f454c46...
    D SYMBOL TABLE:
    D 0000000000400211 g     F .text	0000000000000013 main
    D 0000000000400211 <main>:
    D   400211:	pushq  %rbp
    ...

## The output

The output is the listing: the header line, `.text`, then for each `N` function (in the order of the dump, which is the
address order), its `.globl`, `.type`, label, the instructions with the labels `.L1:`, `.L2:` ... of the jumps inside
the functions, the jump tables in the code, and `.size`. A table is a label and `.quad` lines: `.quad .L5` for a table of
addresses (`jmpq *.L1(,%r11,8)`, a program at a fixed address), and `.quad .L5-.L1` for a table of distances from the table
(`leaq .L1(%rip)`, `addq (,8)`, `jmpq *%reg`, a position-independent program). It is the same bytes as `ftlc -S` prints for the same executable.

## Exit status

| status | meaning |
|---|---|
| 0 | the listing was written |
| 1 | a read or write error |
| 2 | the input is malformed (the line is named on stderr) |
| 3 | valid input that this program does not support yet; it writes nothing on stdout |
| 4 | an arena is too small (the input is too long, or too many symbols, functions, labels or jump tables) |
| 5 | a second dump is needed that the input does not have; stderr is `redump 0xSTART 0xSTOP`, stdout is empty |

Status 3 covers: an address or a jump target of 64 bits (other numbers of 64 bits are fine); two symbols of one kind (function or object) at one address, where the listing would depend on the order of the
sort; a function symbol after the first code line of the dump; and a listed function that no function symbol covers.

## Tests

`check.sh` runs every `tests/cases/NAME.in` and compares the output with `NAME.expected` (status 0), or checks the
status in `NAME.status`. With `REF=path/to/listing` the reference is run on each input as well.

* `tests/cases/c1_calls.cpp`, `c2_data.cpp`, `c3_switch.cpp`: small FTLC programs (calls, loops, objects, string
  literals, a switch). `tests/mkcase.sh FTLC REF CCLISTING NAME` compiles one with FTLC (its options and `-g`), writes its input and its
  expected listing from `ref/listing.cpp`, and checks that the reference listing is FTLC's own `-S` listing byte for byte.
* `c4_table` and `c5_table_pie` (one program with `-O2`, and with `-O2 -pie`): a table of addresses and a table of
  distances. `c6_data_pie` (`-O0 -pie`): the strings and objects of a position-independent program. `c7_tables` and
  `c8_tables_pie` (one program, as above): two tables in one function, second dumps, and other jumps through a register or
  memory. The options of a case are in `NAME.flags` (none: `-O0`). c1 to c3 were made with FTLC 0.4.28, the others with
  0.5.5; the reference of 0.5.5 gives the same listing for all.
* `tests/mkrefusals.sh` makes the refusal inputs from `c1_calls.in` and `c7_tables.in`: `r1_nodump` (no second dump),
  `r2_bignum` (a jump target of 64 bits), `r3_badtag` (a bad tag) and `r4_nor` (a `T` line without an `R` line). They are
  hand-made, so they test the refusals, not the listing.

`ref/listing.cpp` is FTLC's `AsmListing::make`, unchanged, run on the input's bytes (its `main` is renamed, as in
`rux/cclex/ref/dump.cpp`). Build it with `sh ref/build.sh FTLC_SOURCE_TREE OUT`.

The directory's own scratch files go to `$TMPDIR`.
