# The input format of locals.rux and ref/harness.cpp

A function of the WebAssembly back end, as the input of `share_locals` (src/arch/wasm/locals.cpp) needs it: its
instructions with their operands, its blocks with their successors and predecessors, the class of each value and which
values are folded. The text is read line by line. Tokens are separated by spaces or tabs; a `#` starts a comment that
runs to the end of its line; an empty line is ignored. Numbers are decimal, with an optional minus sign.

## Lines

The header comes first, in this order; `folded` and `early` are optional:

```
first F            the first slot number of the locals (the parameter `first` of share_locals), F >= 0
values N           the values are the ids 0 .. N-1, N <= 2048
cls C0 .. CN-1     the class of each value: exactly N numbers; a value with a class below 0 has no slot,
                   a class of 128 or more is not supported (locals.rux exits with status 3)
folded F0 .. FN-1  optional: 1 if the value is folded (expanded to its operands where it is read), else 0
early              optional: the output has the early flags of the blocks
```

Then the blocks and their instructions. A block line starts a block, and the instruction lines after it belong to it.
Blocks are numbered 0, 1, ... in order.

```
block B succ S... pred P...      the successors (in order: for condbr, the true edge first) and the predecessors
inst ID KIND [dead] OPERANDS...  an instruction: its value id ID (each id is given at most once) and its operands
```

The lists `succ` and `pred` may be empty (`block 3 succ pred 1 2`). The order of the `pred` list is the order of the phi
operands: operand k of a phi is the value that comes from predecessor k.

KIND is one of:

| KIND    | what it is                                                   | operands               |
|---------|--------------------------------------------------------------|------------------------|
| `phi`   | a phi (defines a value; may be `dead`)                       | one per predecessor    |
| `val`   | an instruction that defines a value                          | any number             |
| `void`  | an instruction without a value (a call that returns nothing) | any number             |
| `store` | a store                                                      | one or two             |
| `br`    | an unconditional branch: one successor                       | none                   |
| `condbr`| a conditional branch: two successors, the first is the true edge | exactly one (the condition) |
| `ret`   | a return: no successor                                        | none or one            |

Every block has at least one instruction; its last one is a terminator (`br`, `condbr` or `ret`) and no other is. Its
phis come first. An operand is the id of an instruction of the input (so a value is always an instruction's id).

## Checks

The input must describe a function FTLC's IR could have: otherwise the program exits with status 2 and says why. The
checks are: the header lines come first and each is well formed; the ids are below N and each is given once; each block
is numbered in order and has instructions, a terminator last and phis first; a phi has one operand per predecessor; a
terminator has the successors it needs (`br` 1, `condbr` 2, `ret` 0); each operand names an instruction; each succ edge
is a pred edge of the target, the same number of times, and the other way round.

## Output

```
local L0 .. LN-1            L(k) is the slot of value k, or -1 when it gets none
classes C0 ..               the class of each slot, in the order the slots were made
early E0 .. EB-1            (only with `early`) per block, bit 0 for the true edge, bit 1 for the false edge
```

## Exit status

| status | meaning |
|--------|---------|
| 0      | the output is written |
| 1      | a read or write error |
| 2      | the input is not valid (the line and the reason go to stderr) |
| 3      | a class number of 128 or more: valid, but not supported yet |
| 4      | a count is over a limit of the program (see Limits) |

## Limits

The tables of locals.rux have these sizes; an input over one of them exits with status 4, and the reference harness
refuses the same counts with status 4: values 2048, instructions 2048, blocks 256, operands 8192, and the succ entries
and the pred entries of all the blocks 2048 each. The folded values are walked with a stack of 65536 entries; an input
whose walk needs more (only a very wide DAG of folded values can) also exits with status 4, which the reference does
not refuse. The check script does not compare that case.

The reference harness (ref/harness.cpp) returns the same statuses. Its output is FTLC's own `share_locals` run on the
same function.
