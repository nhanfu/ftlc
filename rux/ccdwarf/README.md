# ccdwarf: the DWARF section writer

`ccdwarf.rux` is `src/os/dwarf.cpp` of FTLC 0.5.5 (`dwarf_sections`) as a standalone program. It writes the debug
sections of a program compiled with `-g`: `.debug_info`, `.debug_abbrev`, `.debug_line` and `.debug_frame`.

```
ccdwarf < INPUT > OUTPUT
```

The inputs of `dwarf_sections` come from the rest of the compiler. The program reads them as a text file with one
record per line; `INPUT.md` has the format.

OUTPUT holds each section as a line `NAME SIZE`, the SIZE bytes of the section, and a line end. The bytes are exactly
the ones that `dwarf_sections` gives. As in FTLC, `.debug_frame` is there only when a function has frame rows.

| Status | Meaning |
|---|---|
| 0 | the sections were written |
| 1 | a read or write error |
| 2 | the input is malformed; stderr names the line and the rule |
| 4 | an arena is too small |

Nothing goes to stdout unless all sections are complete.

## What is ported

- All of `dwarf.cpp`: the type, function, variable and global entries, the variant part of the 24 byte library string,
  the abbreviation table, the line program with its file table, and the frame entries.
- The helpers it calls: `put_uleb`, `put_sleb`, `append_shown_name` and `diag_line_file`. The last one is the lookup of
  a source line through the line map, the `#line` marks and the lines of plugin files.

Taken as given, because other parts of the compiler make them: the positions in the code, the frame rows, the frame
offsets of the variables, the debug types, the addresses, and the current directory. Placing the sections in the ELF
file is `elf.cpp`, which is not part of this program.

## Reference

`ref/dwarf_ref.cpp` compiles all of FTLC's sources, unchanged, builds the same structures from the same text and calls
`dwarf_sections`. `ref/build.sh FTLC OUT` builds it with g++-14; this takes about four minutes.

The same binary can also make an input from a real compile:

```
dwarf_ref --dump DUMP REAL -g prog.cpp -o prog
```

It runs the FTLC driver. DUMP gets the inputs of `dwarf_sections` and REAL gets what it returned in that compile.
`ref/mkreal.sh dwarf_ref` makes the cases `tests/cases/real_*` this way from the programs in `ref/real`, and checks that
the text gives the sections of the compile again.

## Tests

```
RUL_LANG=path/to/rul-lang ./check.sh
RUL_LANG=path/to/rul-lang FTLC=path/to/ftlc ./check.sh          # builds and runs the reference too
RUL_LANG=path/to/rul-lang REF=path/to/dwarf_ref FUZZ=5000 ./check.sh
```

`tests/cases` has inputs with the expected output, and `tests/bad` has inputs that must end with status 2. With the
reference, `tests/fuzz.py` also compares random inputs, half of them damaged.

## Limits

The sizes are fixed. An input beyond one of them ends with status 4. The tables were sized to hold FTLC's own sources
compiled with `-g` (15 MB of input, 26,000 functions, 212,000 line entries).

| What | Limit |
|---|---|
| input, output | 16 MB each |
| types, functions, paths, `map`, `mark`, `foreign` and `dbg` lines | 65,536 each |
| members, globals | 131,072 each |
| line entries, frame rows, references to types | 1,048,576 each |
| variables, variable offsets | 524,288 each |
| saved registers | 262,144 |

## A note on FTLC

The lines of a plugin's file start at 0xF0000000 (`diag_foreign_base`), but `source_of` clears the top bit of every
line, because `body_line_flag` is that bit. So the lookup never finds such a line, and it gives the last file of the
line map and a line number near 1.9 billion. The port does the same; `tests/cases/foreign_lines.in` shows it.
