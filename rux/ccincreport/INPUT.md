# Input format of the include report

The program `increport.rux` reads one text stream from standard input and writes the
include report (the same text FTLC's `include_report` prints) to standard output.
The format is the one that `ref/report.cpp` reads and hands to FTLC's own
`include_report`, so a test input can be fed to both.

All numbers are decimal, with no sign and no leading spaces. Fields are separated by one
space. Each record ends with a newline (`\n`). Raw byte blocks (file paths and file texts)
are copied exactly, with no escaping, and are followed by one `\n` that is not part of
the block. Anything not shown here is malformed.

```
ftlc-include-report 1
cxx C
files N
file H PATHLEN TEXTLEN
<PATHLEN bytes: the path>
<TEXTLEN bytes: the text of the file>
... (one "file" block per file, N of them)
edges M
edge P C L
... (M lines)
map K
entry FIRST ORIG PATHLEN
<PATHLEN bytes: the file name of the entry>
... (K entries)
```

| Field | Meaning |
|---|---|
| `C` | `1` when the input is C++ (`cxx 1`), `0` for C. Any other value is malformed. |
| `N` | number of files, at least 1. File 0 is the file being reported. |
| `H` | `1` when the file is a header, `0` otherwise. |
| `PATHLEN`, `TEXTLEN` | byte counts of the path and of the text. |
| `TEXT` | the file's source text, exactly as FTLC reads it (`\r` and `\n` are kept). |
| `M` | number of include edges. |
| `P C L` | the edge goes from file `P` (the including file) to file `C` (the included one), and `L` is the line in file `P` where the include is. Indices refer to the `file` blocks, starting at 0. |
| `K` | number of line map entries. `0` means no map: file 0 is shown with its own lines. |
| `FIRST ORIG` | the map entry starts at line `FIRST` of the merged text and maps it to line `ORIG` of the file `NAME`. `FIRST` and `ORIG` are at least 1. |
| `NAME` | the file name shown for this entry (the path of the entry). |

## Rules

- `FIRST` values must be strictly increasing. This is the `LineMapEntry` order of FTLC.
- With `K = 0` the report lines come from file 0 and use the file name of file 0.
- A line of text is cut at the first `\r` or `\n`; trailing spaces are removed from the shown text.

## Exit status

| Status | Meaning |
|---|---|
| 0 | the report was written (it may be empty when nothing is reported). |
| 2 | malformed input: a field is missing, a number is wrong, or a block is too short. |
| 3 | input the port does not support: tab or other control bytes (below 32, except the line ends) in a shown line, bytes above 126 in a shown line (UTF-8 display width is not implemented), a line over 4095 bytes, an empty caret span, or sizes beyond the port's limits. Nothing is written in this case. |

The reference harness (`ref/report.cpp`) exits 3 on malformed input, which is its own
parse error; that code is not part of the port's behaviour.

## Example

`tests/project_b.in` is a two-file input: `b.cpp` includes `<vector>`, `<map>` and `"h1.h"`,
and `h1.h` is an included project header. The report for it is `tests/project_b.expected`.
