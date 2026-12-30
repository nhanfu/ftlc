# ccstruct: FTLC's control-flow structuring as a Rux program

`ccstruct.rux` turns a control-flow graph into the nested `block`/`loop`/`if` structure that WebAssembly needs. It is a
port of FTLC 0.4.28's `src/arch/wasm/structure.cpp` and `src/backend/flowgraph.cpp`: the dominator-based structurer for
reducible graphs and the dispatch loop (a `br_table` in a `loop`) for irreducible ones.

The reference is `ref/structure.cpp`. It reads the same graph text and calls FTLC's own `Wasm::structure()`, compiled
from the unchanged FTLC sources, and prints the same output. `check.sh` compares the two byte for byte.

## Graph format (input)

One block per line. Blank lines and lines starting with `#` are ignored.

```
block ID KIND [phi] SUCC...
```

- `ID` is the block's index. The blocks must be numbered `0, 1, 2, ...` in the order of the lines. Block 0 is the entry.
- `KIND` is the terminator: `br` (one successor), `condbr` (two: the true target, then the false target), `switch`
  (one or more, the arms in order), `ret` or `unreachable` (none).
- `phi` (optional) says the block starts with a phi, which makes a jump into it need copies (FTLC's `Copies` event).
- `SUCC` are block indices, each below the number of blocks.

Example, a while loop:

```
# header 1, body 2, exit 3
block 0 br 1
block 1 condbr 2 3
block 2 br 1
block 3 ret
```

Blocks that cannot be reached from block 0 are allowed; they produce nothing.

## Output

The first four lines give the results, then one line per event:

```
states N
dispatch 0|1
max_depth N
table V0 V1 ...
NAME A B NEG
```

`states` and `dispatch` describe the dispatch loop (`dispatch` is 1 when the graph was irreducible and was structured
through a dispatch loop). `max_depth` is the largest number of open labels. `table` is the flat `br_table` target list
(one line, `table` alone when it is empty). Each event line has a name, two unsigned numbers `A` and `B` (0 when unused),
and `NEG` (0 or 1). Names are FTLC's `Ev` values: `Block`, `Loop`, `If`, `Else`, `End`, `Code`, `Copies`, `Br`, `BrIf`,
`BrTable`, `SetState`, `Return`, `Unreachable`. The unsigned number `4294967295` is FTLC's `~0u`.

`Code A B` is the block `A` in its `B`-th code piece (`B` is 0 unless the block has setjmp calls, which this port does
not handle). The `setjmp` variant (`structure_setjmp`) and the `early` parameter of `structure` are not ported.

## Exit status

| status | meaning |
|---|---|
| 0 | the structure was printed |
| 2 | malformed input (the reference also exits 2 on this) |
| 3 | unsupported: the graph is larger than the program's fixed memory (`MAXB` blocks, `MAXE` edges, `MAXV` nodes with dispatch nodes, `MAXEV` events); nothing is printed |
| 4 | internal error: a limit the program checks was reached in an unexpected place; nothing is printed |

The program prints nothing unless it can finish; it never prints a guess.

## Files

- `ccstruct.rux`: the program (`ruxc ccstruct.rux OUT`, then `OUT < graph`).
- `ref/structure.cpp`, `ref/build.sh`: the reference, FTLC's structurer built from an FTLC source tree.
- `ref/gen.cpp`: random graphs from a fixed seed (`gen SEED COUNT MAXBLOCKS OUTDIR`).
- `tests/hand/*.graph` with `*.expected`: hand-written graphs and the reference output for each.
- `tests/limit/*.graph`: graphs the program must refuse with status 3.
- `check.sh`: builds everything and compares.
