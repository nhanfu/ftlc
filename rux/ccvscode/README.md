# ccvscode: the VS Code grammars of FTLC as a Rux program

A port of the text grammars written by `--emit-vscode=DIR` (FTLC's `src/driver/vscode.cpp`). `ccvscode.rux` reads one
letter per line and writes the file of that letter (the same bytes FTLC writes):

| letter | file |
|---|---|
| `D` | `syntaxes/ftlc-holes-dollar.tmLanguage.json` |
| `B` | `syntaxes/ftlc-holes-brace.tmLanguage.json` |
| `2`, `3`, `4` | `syntaxes/ftlc-holes-fence2.tmLanguage.json` (and 3, 4) |
| `E` | `syntaxes/ftlc-escapes-brace.tmLanguage.json` |

Usage: `printf 'D\nE\n' | ccvscode > out`. A malformed line exits 2 with nothing written; every line is checked before
any output is written.

## Not ported

- `ftlc-literals.tmLanguage.json` (letter `L`) and `package.json` (letter `P`): both read the plugin registry
  (`Plugin::all()`, the `literals`, `grammar` and `language` fields of each plugin), which this program does not have.
  They exit 3.
- The `emit` function itself: creating the directory, the check that an existing `package.json` belongs to this
  project, and the file writes. The program writes to stdout only.
- The `Writer` helpers that are not used by the six grammars above (for example `done()` is only the final newline).

`check.sh` runs the cases against FTLC's own `--emit-vscode` output (`FTLC=path/to/ftlc`), byte for byte, and checks the
status-3 and status-2 cases in `tests/status/`.
