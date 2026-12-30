# cclocals: the local slot sharing of the WebAssembly back end

`locals.rux` is `share_locals` (`src/arch/wasm/locals.cpp` of FTLC 0.4.28) as a standalone Rux program. It reads a
function in a small text format (see [FORMAT.md](FORMAT.md)) and prints the slot of each value, the class of each slot
and, when the input asks, the early flags of the blocks.

| File | What it is |
|------|------------|
| `locals.rux` | the program |
| `FORMAT.md` | the input and output formats, the checks, the exit statuses and the limits |
| `ref/harness.cpp` | the reference: FTLC's own `share_locals` (unchanged `locals.cpp`, reached through `unity.cpp`), run on the parsed function |
| `ref/build.sh` | builds the reference against an FTLC source tree |
| `ref/gen.cpp` | seeded random valid functions (`gen SEED > INPUT`) |
| `tests/hand/` | hand-written functions with their expected output, and invalid inputs with their status |
| `tests/limits/` | inputs over the limits (status 4) |
| `check.sh` | runs all of the above |

## Build and test

They need Linux x86_64 and a built Rux checkout:

```sh
export RUL_LANG=/path/to/rul-lang
sh rux/cclocals/ref/build.sh /path/to/ftlc-src /path/to/refdir/harness   # the reference, once (a few minutes)
REF=/path/to/refdir/harness SEEDS=1000 sh rux/cclocals/check.sh
```

Without `REF` the check runs the hand tests against their expected outputs only, and says that the seeded inputs were
not compared. The expected outputs are FTLC's: they were written by the reference harness, never by `locals.rux`.
