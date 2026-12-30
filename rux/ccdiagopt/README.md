# FTLC diagnostic options in Rux

`ccdiagopt.rux` is a standalone port of FTLC's warning and diagnostic option state:
`src/support/diag_options.cpp` and the diagnostic branches of the driver's `parse_args`.
It takes the options, resolves the warning groups for the language of the first input
(C++ when there is none), applies `--pragma=` directives through `diag_pragma`, and prints the
resulting state.

```sh
export RUL_LANG=/path/to/rul-lang
"$RUL_LANG"/rux/build/ruxc rux/ccdiagopt/ccdiagopt.rux /tmp/ccdiagopt
/tmp/ccdiagopt -Wall -Wextra -Werror=unused-variable
```

The options are those of FTLC that touch diagnostic state: `-w`, `-Wall`, `-Wextra`, `-Wunused`,
`-Wperf`, `-Weverything`, `-W<name>`, `-Wno-<name>`, `-Werror`, `-Wno-error`, `-Werror=<name>`,
`-Wno-error=<name>`, `-Wfatal-errors`, `-Wno-implicit-function-declaration`,
`-Wno-int-conversion`, the unknown-warning switches, `-ferror-limit=<n>`, `-fmax-errors=<n>`,
`--color`/`--colour`, `-fdiagnostics-color[=<when>]`, `--diagnostics-format=text|json`,
`--raw-diagnostics`, `--all-warnings`, `--all-candidates`, `--lib-frames`, `--fix`,
`--fix-dry-run`, `-x`, `-std=`, `--std=`, `-ansi`, `--` and input names (for the language and the
`--fix` inputs). `--pragma=TEXT` is this program's only extension: it calls `diag_pragma` on that
text at line 1, 2, ... in argument order, like the directives met while lexing.

The output has one `key value` line per field, the ordered group and `werror_names` lists, every
pragma operation, the stored unknown pragma names, and one line per warning with its name, group
mask, `enabled`, `explicit_set`, `asked`, `requested`, `warn_permerror`, `warning_is_error`,
`pragma_enables` and its pragma level at the probe location. Unknown warning options are printed to
stderr exactly as FTLC prints them (text, or JSON with `--diagnostics-format=json`).

## Reference and tests

`ref/dump.cpp` is the reference: it includes FTLC's `unity.cpp` unchanged and calls the real
`parse_args`, `diag_resolve_warning_groups`, `diag_pragma`, `diag_state()` and the functions of
`diag_options.cpp`, including the `Suggester` edit distance in `src/support/diag.cpp` for
suggestions. It adds a dummy `ccdiagopt-dummy.cpp` input when `parse_args` has none and treats
`--pragma=` arguments as `diag_pragma` calls, then prints the same lines.

```sh
sh rux/ccdiagopt/ref/build.sh /path/to/ftlc-0.4.28 /tmp/refdump
REF=/tmp/refdump sh rux/ccdiagopt/check.sh   # compares byte for byte with the reference
sh rux/ccdiagopt/check.sh                    # uses the recorded hashes in tests/expected
FTLC_SRC=/path/to/ftlc-0.4.28 sh rux/ccdiagopt/check.sh   # builds the reference first
```

`check.sh` builds the Rux program and compares it with the reference and with the 139 recorded
cases in `tests/cases/` (each `.args` file has one argument per line; `tests/expected` has the
status and the SHA-256 of stdout and stderr of each case). It also checks that unsupported options
end with status 3, print no state, and name the option on stderr.

Besides these cases the port was compared with the reference on all 79 warnings with
`-W`, `-Wno-`, `-Werror=` and `-Wno-error=` (316 options), all leveled names with `=0`, `=1`, `=`
and no `=`, 300 random unknown warning names for suggestions, 128 `-std=` values, 300 random
combinations of options and pragmas, and several hundred more targeted option combinations.

## Limits and unsupported options

- Other FTLC options, plugin warnings (`-Wplugin-<name>` is accepted only as an unknown warning
  name, as it is in a build without plugins), reading pragmas from source files, and `-Wl,`,
  `-Wa,`, `-Wp,` are not implemented. An option outside this scope ends with status 3 and prints
  no state; it never guesses. Status 2 is a wrong value of a supported option, as in FTLC.
- The reference has to add a dummy input, so `-x` as the last option is interpreted by the
  reference as `-x ccdiagopt-dummy.cpp`; this program reports FTLC's real `'-x': missing argument`
  error instead.
- Memory is in fixed arenas (`str` 1 MiB, output 64 KiB, an argument 8 KiB, 512 groups/werror
  names/pragmas, 256 pragma names/unknown messages); overflow ends with status 4.
- JSON strings are escaped as FTLC does, including UTF-8 validation; colors in error messages are
  emitted for `always`, while `auto` cannot ask the system whether stderr is a terminal.
- The `--pragma` state uses no `line_order` or `unit_lines` (there is no file to map); the pragma
  location arithmetic is the same with those tables empty.
