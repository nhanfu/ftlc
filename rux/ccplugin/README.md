# rux/ccplugin: FTLC's plugin helpers in Rux

A port of the plugin system of FTLC 0.4.28 (`src/plugin`) to Rux, piece by piece. Nothing here is used by the FTLC
build. The reference is FTLC's own code: `ref/harness.cpp` includes FTLC's unity source unchanged and calls its
functions, and `check.sh` compares the two on the same scenarios.

## Build and check

```sh
export RUL_LANG=/path/to/rul-lang          # built with bash rux/bootstrap.sh
FTLC_SRC=/path/to/ftlc-0.4.28 FTLC=/path/to/ftlc sh rux/ccplugin/check.sh
```

`FTLC_SRC` is a source tree of FTLC 0.4.28 with `build/gen` (the default is the read-only reference copy). The
reference is built with `FTLC` (its `build/stage2` by default) and nothing is written into `FTLC_SRC`. The program is
built with `ruxc --lib=rux`; no `--allow-unverified`. Scratch files go to `$TMPDIR`.

## What is ported

| Piece | FTLC source | Rux | Scenario |
|---|---|---|---|
| `cxx_string`, `utf8_invalid`, `iequal`, `trim` | `plugin.cpp`, `load.cpp` (`Plugin::trim`) | `cxxstr.rux` | `cxx.scn`, `utf8.scn`, `iequal.scn`, `trim.scn`, `escapes.scn` |
| `is_c_cxx_keyword`, `project`, `plain_identifier`, `field_name` | `load.cpp` | `names.rux` (keyword table generated from `load.cpp`) | `keyword.scn`, `project.scn`, `field.scn` |
| `is_load_pattern`, `component_matches` | `load.cpp` | `patmatch.rux` | `glob.scn` |
| `json_string` | `plugin.cpp`, `diag_render.cpp` (`json_str`) | `jsonstr.rux` | `json.scn` |
| `scan_number`, `parse_number` (integer side) | `load.h`, `load.cpp` | `numbers.rux` | `number.scn` |
| `bind_field` | `load.cpp` | `fields.rux` | `bind.scn` |
| `parse_double`, `parse_float`, `float_in_range` | `load.cpp` (`parse_floating`) | `floats.rux` (uses `rux/ccast/fnum.rux`) | `float.scn` |
| `find`, `find_literal`, `find_loader`, `find_provider` | `plugin.cpp` | `registry.rux` (a table of this tree's plugins) | `registry.scn` |
| `set_warnings`, `warnings_on`, `warning_flag` | `plugin.cpp` | `registry.rux` (flags in arena slot 7) | `warnings.scn` |
| the Doc of `plugin.h` (nodes, kids, text, errors), `scan_number` with the readers' rules | `plugin.h`, `load.h` | `docload.rux`, `docnum.rux` | `jdoc.scn` (through `jsonload`) |
| the JSON reader, `Reader` and `parse` | `plugins/data/json.cpp` | `jsonload.rux` (dump in `docdump.rux`) | `jdoc.scn` |
| the CSV reader, `parse` (no shape or infer) | `plugins/data/csv.cpp` | `csvload.rux` | `cdoc.scn` |
| the TOML reader, `parse` (tables and key records in `tomlload.rux`, numbers through `docnum`) | `plugins/data/toml.cpp` | `tomlload.rux` | `tdoc.scn` |
| `read_load_file`, `glob_pattern` and `glob_files` for a pattern with no wildcard (a literal walk) | `load.cpp` | `loadfile.rux` (`lfile`, `lglob` ops) | `lfile.scn`, `lglob.scn` (fixtures in `tests/fixtures`) |

`ccplugin.rux` is the program: it reads a scenario on stdin (one case per line: an operation name, a TAB, the argument
with `\\` and `\xHH` escapes), runs the operation and prints the result escaped the same way. The operation names are
packed into integers (one byte per letter), so there is no string table. An operation that is not ported ends the
program with status 3 after flushing the output of the earlier cases.

## Not ported yet

The rest of `src/plugin` depends on FTLC's own C++ front end (tokens, AST, sema) or on data structures that have no
Rux form yet. In order of what is needed next:

- **Loaders** (`load.cpp`): `glob_pattern` and `glob_files` with a wildcard (`*`, `?`, `**`): they list a directory, which needs
  `getdents`, and the runtime has none, so the op refuses such a pattern. `Parser::load_variable`, which needs the compiler's types.
- **Registry** (`plugin.cpp`): `find_collect`, `add_uses` and `with_hook`. The lookups and the warning flags are ported
  (`registry.rux`) over a table of the five plugins in this tree (`csv`, `json`, `re`, `sql`, `toml`). The reference
  harness registers the same fields, since it does not link the plugins, so the table has to follow `plugins/` by hand.
- **Plugin data** (`plugin.h`): `Diags`, `Out`, `Doc`, `Program`, `Decl`, `Type`. These need a Rux representation
  before any hook can be ported.
- **Hooks** (`derive.cpp`, `view.cpp`, `collect.cpp`, `explain.cpp`) and the emitter (`emit.cpp`: output paths, the
  manifest, file writes, `hex_hash`): they act on the parsed program, so they wait for a port of the parser.
- **Lexer helpers** used by the plugin API (`skip_cxx_token`, `skip_cxx_hole`, `skip_cxx_literal`, in
  `front/lexer.cpp`): outside `src/plugin`, not started.

The plugins in `plugins/` (data, sql, regex, si, soa, layout) are not part of this port. Their behaviour depends on the
hooks above.

## Notes on the Rux side

- `floats.rux` imports `ccast.fnum` (a module of the same `rux` library, read here and not changed). It needs the
  `DIVERGE` capability, because that module's `ilog2` loop has no bound; `ccplugin.rux` declares `cap STDIO|DIVERGE`.
  A value's text is limited to 500 bytes (fnum's source buffer); a longer one ends the program with status 2.
- Module functions are called as `module::name` (`cxxstr::cxx_string`), and a module that calls another names it with
  its own `use` line.
- A region that a function writes must be passed with `mut`; the compiler warns when a call to a writing function is
  missing it.
- A loop bounded by a parameter needs a counter in its condition (`while i < n && steps < 65536 @bound(65536)`), since
  the prover does not track the starting value of a variable. The verifier accepts bounds up to 1000000.
- A function takes at most four non-region parameters, so two ranges of one region are passed as offsets into it,
  with the operations' arguments split at a 0x1F byte.
- The `data` blocks of a program share one region: `name[k]` reads the region from its start, so an item is read at its
  own offset (`name["ITEM.off" + k]`). `names.rux` reads its keyword table at offset 0, where it happens to be.
