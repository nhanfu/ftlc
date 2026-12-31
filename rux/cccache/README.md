# cccache: FTLC's build cache as a standalone Rux program

`cccache.rux` ports the namespace `Ftl::BuildCache` of `src/driver/cache.cpp` (FTLC 0.5.5) with what it uses of
`src/support/track.h`, `src/support/hash.h` and the file functions of `src/support/support.cpp`. Its files are FTLC's
own: a cache that `ftlc --cache=on` made can be read, extended, evicted and cleared by `cccache`, and `ftlc` takes its
hits from a cache that `cccache` stored.

## Build and test

```sh
"$RUL_LANG"/rux/build/ruxc cccache.rux cccache
RUL_LANG=/path/to/rul-lang FTLC=/path/to/ftlc-source TMPDIR=/tmp sh check.sh
```

`FTLC` is a source tree with a built `build/stage2`. `check.sh` builds the program (all proof obligations must hold)
and the reference harness `ref/cache_ref.cpp`, which includes FTLC's `cache.cpp` unchanged, and starts `tests/run.py`.
Its groups:

| Group | What is compared |
|---|---|
| `formats` | encode, decode, `result_key` and the hash on random records; cut, changed, and malformed but rightly sealed files |
| `configs` | `config` for `FTLC_CACHE`, `FTLC_NOCACHE`, `FTLC_CACHE_DIR`, `XDG_CACHE_HOME`, `HOME`, `FTLC_CACHE_SIZE`; the entry paths |
| `observing` | the observed values and stat signatures of files, directories, links, a fifo, missing and too long paths |
| `marking` | `CACHEDIR.TAG` and the atomic write |
| `lookups` | stores, lookups, changed inputs, more than eight candidates, damaged and missing files; both trees must be equal |
| `evicting` | `evict` on random caches with set times and sizes |
| `counting` | the counters, their fold at 64 KiB, malformed totals, and both programs counting at the same time |
| `with_ftlc` | the `ftlc` binary: the output of the cache commands, and caches passed between it and `cccache` in both directions |

## Commands

`cccache [OPTION]... --cache=stats` and `--cache=clear` print what `ftlc` prints with the same arguments and
environment: the options before them count (`--cache`, `--cache=on`, `--cache=off`, options that take a value), as does
an `FTLC_` variable that keeps compiles out of the cache.

The other commands call one function each. All but the first two groups use the cache that `config` finds in the
environment.

| Command | Function |
|---|---|
| `config -\|0\|1 0\|1` | `config(flag, always_dir)`: enabled, directory, size |
| `hash` | `hash128` of stdin |
| `encode-result`, `encode-manifest`, `encode-pack` | records on stdin to the sealed file |
| `decode-result`, `decode-manifest`, `decode-pack` | the file on stdin to records, or `bad` and exit 1 |
| `result-key KEY` | `result_key` of the `dep` records |
| `observe R\|P\|D\|C PATH`, `sig 0\|1 PATH`, `read-value PATH` | `observe`, `Track::stat_sig`, `Track::read_value` |
| `entry m\|r\|p KEY`, `mark`, `put PATH` | `entry_path`, `mark`, `put_atomic` |
| `lookup KEY` | the result as records, or `miss` and exit 1 |
| `store KEY` | `store` of the `dep` and result records on stdin |
| `evict`, `count 0\|1\|2`, `totals` | `evict`, `count_outcome` (hit, miss, not cacheable), `stats_totals` |
| `build-id [PROGRAM]` | `build_id` of this program, or of another one: the id under `id/` is the one it would write |

A KEY is 32 hex digits: the directory and the name of a file in `m/` together. A record is a line of tokens separated
by a space; a token is a bare word or a string in quotes with `\\`, `\"` and `\xHH`.

```
err TEXT                      plugin_dir TEXT              emitters 0|1
output KIND PATH BYTES PLUGIN                              one output of a result
dep KIND PATH VALUE                                        a dependency: R, P, D or C
candidate KEY                                              ends a manifest's candidate: the dep lines before it
func KEY CODE REUSED                                       a function of a pack
```

Exit status: 0 done, 1 a miss or a malformed file, 2 a malformed command line or record, 3 a limit.

## Not ported

- `cache_key` (`src/driver/main.cpp`): the key needs the parsed options, the plugins and the target of the compiler. The
  key is an argument here.
- `replay`, which writes the outputs of a hit to their places; `lookup` prints them.
- `Track::Recorder`: the compiler fills it while it reads its inputs. The dependencies are records here.
- `help`, `run`, `upgrade`, `--diff-opt` and `@file` arguments, which `ftlc` handles before the cache options.
- The colors of the `--cache=WORD` error on a terminal.
- `Ftl::Run` at the end of `cache.cpp` (starting programs), which is not part of the cache.

## Limits and differences

- All strings of one run, with the files it holds, take at most 128 MiB (a region of more than 16777216 elements cannot
  be proved); 262144 cache entries or dependencies, 65536 outputs, 16384 candidates. Past a limit the exit status is 3.
- Two dependencies with the same kind and path (the recorder never makes them) keep their order here; `std::sort` does
  not promise one.
- `readdir` errors and the interrupted system calls are handled as in FTLC, but no test makes them happen.
