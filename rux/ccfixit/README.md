# ccfixit: FTLC's fix-it engine as a standalone Rux program

`ccfixit.rux` ports `src/support/fixit.cpp` of FTLC 0.4.28: it takes the fix-it suggestions attached to compiler
diagnostics, resolves them against the source text, previews them, and applies them (or prints a unified diff in
dry-run mode).  The reference is `ref/fixit_ref.cpp`, which includes FTLC's `unity.cpp` unchanged (the technique of
`rux/cclex/ref/dump.cpp`) and calls `fix_prepare`, `fix_commit`, `fix_hint` and `diag_fix_finish` directly.

The sources are split like `rux/pp`: `ccfixit.rux` is the entry point and `parts/core.rux` is the module holding the
arenas, `data` block, `extern` declarations and the parts `base`, `files`, `fix` and `finish`.  The program is proved
by `ruxc` (1840 proof obligations, all proved).

## Build and test

```sh
export RUL_LANG=/path/to/rul-lang
"$RUL_LANG"/rux/build/ruxc --lib=rux/ccfixit rux/ccfixit/ccfixit.rux /tmp/ccfixit

# build the reference once (runs g++ on FTLC's unity source; several minutes)
sh rux/ccfixit/ref/build.sh /tmp/claude-1000/s/215139395683/scratchpad/ftlc-base /tmp/fixit_ref
REF=/tmp/fixit_ref TMPDIR=/tmp sh rux/ccfixit/check.sh
```

`check.sh` copies each test's `files/` directory twice, runs the reference and `ccfixit` in separate copies with the
test's `input` on stdin, and compares exit status, stdout, stderr, and the resulting directory tree (types, modes,
symlink targets and file bytes).  With `VERBOSE=1` it prints diffs on failure.  The 65 tests under `tests/` cover
mode off/apply/dry-run, text and JSON output, colors, previews, resolution failures, macros, include-line scanning,
BOM/CRLF/no-newline files, permissions, atomic-write failures, symlinks, unified diffs, describe strings, line maps and paths.

## Input format

The input is a line-oriented text format read from stdin.  Blank lines and lines whose first non-blank character is
`#` are ignored.  A line is split into tokens on spaces and tabs.  A token is either a bare run (up to the next space
or tab) or a double-quoted string with escapes `\n`, `\r`, `\t`, `\\`, `\"` and `\xHH` (two hex digits).  An empty
string is `""`.  Commands and their arguments are:

Global commands (before the first `diag`; in any order):

```
mode off|apply|dryrun      default off        FixMode::Off / Apply / DryRun
color none|always          default none       color on previews and messages; auto is exit 3
format text|json           default text       text or FTLC's JSON fix_summary
width N                    default 1          width passed to preview (gutter padding)
unit PATH                  optional           diagnostic source file (raw bytes, line 1 based)
input PATH                 repeatable         compiled input paths passed to diag_fix_set_mode
map LINE FILE ORIGLINE     repeatable         a LineMapEntry: preprocessed line LINE maps to FILE:ORIGLINE
macro LINE COL             repeatable         a SrcLoc of a macro invocation start (diag_fix_set_macro_starts)
```

`map` entries must be in non-decreasing `LINE` order (the reference uses `upper_bound`).  Each path is used as FTLC
uses it: relative to the process's current directory.  `unit` is read with the regular-file check; if it cannot be
read the program exits 2.  Without `unit` the source is empty and the input path name is `<input>`.

Diagnostics are blocks in input order:

```
diag LINE COL
  help STRING              a non-empty help enables the preview (fix_no_preview suppresses it)
  span LINE COL LEN        has_span, span_at, span_len for FixEdit::Span
  insert_after 0|1         insert_after flag (disables Span edits)
  suggest_only 0|1         fix_suggest_only: preview, but never commit
  no_preview 0|1           fix_no_preview
  usable 0|1               default 1; 0 makes fix_prepare return false (as a non-snippet diagnostic)
  edit at LINE COL LEN STRING
  edit token LINE COL STRING
  edit after LINE COL STRING
  edit span STRING
  edit include STRING
end
```

Each `edit` adds one `DiagFixEdit` of the corresponding kind, in order.  `end` is required.  Commands other than
`diag` after the first block are a format error.

### Output contract

The harness calls `fix_prepare` and `fix_commit` for each diagnostic with `fix`, exactly as `render_text`/`render_json`
does (width is `80` and preview text is discarded in `json` format).  Previews produced by `fix_commit` are written
to stderr as they occur (text format only).  Then:

* mode `off`, format `text`: if there is at least one fixable suggestion, `fix_hint` is written to stderr followed by
  a newline; otherwise nothing.
* mode `off`, format `json`: nothing is written.
* mode `apply` or `dryrun`: `diag_fix_finish` writes the unified diff (dry-run) to stdout, and the
  `not fixed`/`error`/`fixed`/summary messages to stderr.  In `json` format the summary is the line
  `{"kind":"fix_summary","text":"..."}` on stderr and stdout is still the diff.  As in `fixit.cpp`, text messages
  start with a blank line; styles follow `color` (and are off in JSON).

Exit status: 0 on success (including applied, refused, or failed writes, which are part of the output); 2 for a
malformed input line, missing unit file, or I/O error reading the unit; 3 for an unsupported request (currently only
`color auto`, where FTLC's answer depends on `isatty`/environment) or a fixed-capacity limit (path 8190 bytes, more
than the table sizes in `parts/core.rux`, text/file size over 16 MiB, line/op tables over their limits).  A malformed
diagnostic that would make C++'s `std::string::replace` throw during preview (a negative or past-end replacement
position from overlapping edits on one line) also exits 3 rather than aborting.

## Scope and limits

Everything `fixit.cpp` does is ported: the five edit kinds; `resolve` with line map, source line CR truncation,
`token_len`, ident-span checks, macro-invocation rejection; stable sorting; `describe`/`quote_short`; the same
128-bit `Hasher` of `support/hash.h` for dedupe; preview with palette styles,
tab expansion, UTF-8 display columns and multi-edit underlines; `fix_hint`; finish validation against the original
file (`fixable_file`, regular files and cwd/inputs, line content checks, whole-line and overlap conflicts); applying
edits with `apply_edits`; the exact simplified-Myers `unified_diff` including hunk grouping and
`\ No newline at end of file`; atomic writes with temp file, `fchmod` mode preservation, `fsync`, `rename`, BOM
restore and unlink on failure; and JSON string escaping with invalid-UTF-8 replacement.

Not part of the port: the surrounding diagnostic renderer (`render_text`/`render_json`), because this is a standalone
fix-it program and its input supplies the `Diagnostic` fields directly.  Consequently diagnostic messages, snippets,
notes, labels and `(ftlc --fix)` help suffixes are not printed; `help` only controls whether a preview is generated.
`line_marks` are not modeled (`fixit.cpp` only asks `map_line(..., false)`, which ignores them).  The input format
cannot express `diag_fix_set_line_marks`; `macro` covers `diag_fix_set_macro_starts`.
