# drop_stores_of_loaded_values: unresolved cases

## 1. Walk length depends on Const instructions the plain format hides (refused, exit 3)

FTLC's walk in `drop_stores_of_loaded_values` (src/ir/dse.cpp) spends one of its 32 steps on every instruction it
examines, and on every hop to a single predecessor. `Const` instructions are instructions in FTLC, so they use
steps too. The plain IR text (`IR::print`) does not print them; a constant operand is a bare number.

Minimal C: `st_u_depth_11.c` (a store eleven `if (c > i)` levels below the load).

- FTLC: no change. Each level costs three steps (hop, `Sgt`, its `Const`), so the load is out of budget.
- Port before this fix: removed the store (it counted two steps per level).
- Port now: refuses, exit 3, with a stderr message. Nothing is written to stdout.

Why the port cannot decide this from plain text: the port finds the load at step `s`. FTLC finds it only if
`s + h <= 32`, where `h` is the number of hidden Consts it walks. `h` is not in the plain text. The port refuses
when `s <= 32 < s + nums`, where `nums` is the number of numeric operands on the walked instructions. Each printed
number is at most one hidden Const, so this is an upper estimate of `h`.

Residual risk, not reproduced by any test: FTLC also keeps unused `Const` instructions (for example `%45 = Const #0`
in the entry block of the full format). They have no printed operand, so `nums` cannot count them. If one sits in a
walked block before the load, FTLC can refuse a walk that the port accepts. The port would then drop a store that
FTLC keeps.

Ruled out: the walk's control flow. The port's loop, hop rule, dead-skip, and side-effect break match FTLC; the
only difference is the uncounted Consts.

## 2. Over-refusal when one constant is shared (exit 3, FTLC unchanged)

`nums` counts each numeric operand as a Const. FTLC shares one Const among uses, so the estimate can be too high.
The result is a refusal where FTLC keeps the store, and nothing is wrong in the output.

Minimal C: 12 nested `if (c) { ... }` with `long x = *p;` before them and `*p = x;` innermost (the same shape as
`st_u_depth_11.c`, with `c` in every condition). FTLC: no change. Port: exit 3 with the stderr message.

## Testing

- `cmp.sh` (plain compare, `EXTRA` = this folder's tests): same=68, diff=0, unsupported=1 (`st_u_depth_11.c`, by
  design), FTLC changed the IR in 16 of 16 changed files.
- The per-file check on the depth series (8 to 15) and the shared-constant series: no byte difference in any
  accepted output. Every accepted output equals FTLC's after-IR.
