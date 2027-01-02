# thread_decided_branches: the sinking step is not ported (coverage gap)

## Reproducer

`tests/st_02_sink_one_succ.c`:

```c
int g(int a, int b) {
    int x = a ? 1 : 0;
    int y = b * 5;
    if (x)
        return y + 2;
    return 7;
}
int main(void) { return g(3, 4); }
```

## What FTLC does

Before it threads, FTLC's `thread_decided_branches` (src/ir/jumpthread.cpp, the sinking loop) moves "work"
out of a CondBr block `b` with two or more predecessors: the non-condition instructions (here `y = b * 5`)
are cloned into the successors that use them, and removed from `b`. Only loads, stores and decision ops
(add..shr, compares, select, zext/sext/trunc, not) are sunk, and only 1..6 of them. Then the block that is
left is threaded: the decided edge from the predecessor goes straight to the target. For the reproducer,
`y` is sunk into the then-block, and the edge from the `x = 0` predecessor goes straight to `return 7`.
FTLC's `--after` differs from `--before`.

## What the port does (before this change)

The port has no sinking step. It threads `b` with `y` still in it, and its output differs from FTLC's (exit
0, wrong IR). The port's `is_decision_block` accepts `Mul` as a decision op, which is why it threads the block
at all.

## What the port does now

`sink_may_apply()` in `thread_decided_branches.rux` runs before threading. It is a superset of FTLC's sinking
conditions: a CondBr block with two or more predecessors whose non-condition instructions are 1..6 loads,
stores or decision ops. When one exists, the port exits 3 and writes nothing. It never emits output that
FTLC would have changed by sinking first.

Coverage cost:
- FTLC changes these tests and the port refuses them (exit 3): `st_01`, `st_02`, `st_04`, `st_06`, `st_08`,
  `st_12`, `st_31`, and the corpus file `34_vla.c` (the last one was matched before the guard; I did not
  check which block triggers the refusal there).
- FTLC does not change these, and the port refuses them too (the guard is a superset): the corpus file
  `20_ternary.c`. Earlier tests I wrote with this shape were deleted when they were found unchanged.

## Why it is not fixed

Porting the sinking step needs three things the program does not have: cloning instructions into successor
blocks (with the use-rewriting that goes with it), splitting an edge when a successor has several
predecessors (`split_edge` in FTLC, which creates a new block and shifts later block ids), and the use-count
bookkeeping for uses in phis and in the successors' successors. That is a new transformation step, not a
small change to this program, so the port refuses those inputs instead.

## Fixed: 64-bit literals typed as i32

The IR text gives a literal operand no type, and one that fits 32 bits is taken as i32. A switch on a 64-bit
literal with a negative case then went to the default, and `Eq -1, 4294967295` was true. A switch is now 64-bit
if a case needs more than 32 bits, and a compare of two literals if one does not print as a signed i32
(`tests/st_33_switch_long_negative.c`). Still guessed: a 64-bit switch on a negative literal whose cases are all
below 2^32.
