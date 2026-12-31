# ccrun: `ftlc run` and `ftlc --diff-opt` in Rux

`ccrun.rux` ports `src/driver/run.cpp` of FTLC 0.5.5, with what it uses from `src/driver/cache.cpp` (`spawn`,
`temp_fd`, `config`, `mark`, `record_lock`), from `support/` (`Hasher`, `fatal`, `diag_driver_message`, `temp_root`)
and from `main.cpp` (`takes_value`, `is_object_path`, the expansion of `@file` arguments). It is not a compiler: it
starts one.

```sh
export RUL_LANG=/path/to/rul-lang
"$RUL_LANG"/rux/build/ruxc --lib=rux/ccrun rux/ccrun/ccrun.rux /tmp/ccrun
FTLC=/path/to/ftlc /tmp/ccrun run hello.c args
FTLC=/path/to/ftlc /tmp/ccrun --diff-opt hello.c args
```

`FTLC` names the compiler; a name without `/` is looked up in `PATH`, and without `FTLC` it is `ftlc`. The arguments
are those of `ftlc`. Any other command line prints a usage text and exits with 2.

| File | Contents |
|---|---|
| `ccrun.rux` | the entry point |
| `parts/core.rux` | the state, the C functions, `ftlc run` with and without the cache |
| `parts/base.rux` | strings, messages (text, colors, JSON), `--help` |
| `parts/args.rux` | `@file`s, options, units; starting processes; temporary files |
| `parts/cache.rux` | the hash, the cache directory, `CACHEDIR.TAG`, locks, eviction |
| `parts/diff.rux` | `--diff-opt` |

`ruxc` proves the program (index and buffer ranges). The C functions of `libc.so.6` that it calls are outside the
proof, as are the addresses that it gives them.

## Tests

```sh
RUL_LANG=/path/to/rul-lang FTLC=/path/to/ftlc TMPDIR=/private/dir sh rux/ccrun/check.sh [TEST...]
```

Each `tests/NAME.sh` runs once with FTLC and once with ccrun, each time in a new directory with the same name and an
empty cache, so that the names in `run/` and in the compiler's own cache must be equal too. Compared are stdout,
stderr and exit status of every command, and the type, mode, name and content of every file left behind.

## Differences from ftlc

- **`unchanged()` is not ported.** Before FTLC compiles a cached program again, it asks its own compile cache, in the
  same process, whether the executable is still right; that takes `cache_key` of `main.cpp`. ccrun always starts the
  compiler with `--cache=on`, which answers from the same cache. The output, the status and the `stats` file are the
  same. What differs: a hit costs one more process and a rename, the executable is a new file each time, and the
  eviction runs after a hit too (visible only when `FTLC_RUN_CACHE_MAX` was lowered since the last compile).
- Linux x86_64 only, with glibc 2.33 or later (`stat`, `lstat` and `fstat` as symbols). The branches for Windows, WASI
  and macOS, and the names of cross compilers (`ftlc-<target>` in messages), are left out.
- Fixed room: 16 MiB for arguments, `@file`s and texts, 1048576 arguments, and the first 262144 executables of the run
  cache for the eviction. Past the first two ccrun prints `out of room` and exits with 1.
- `--diff-opt` keeps the outputs in their temporary files and compares them in pieces, where FTLC reads them into
  memory.

`check.sh` has no test for a failing `fork`, `mkdtemp` or `mkstemp`.
