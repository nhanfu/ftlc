# ccsema/min: Task 1, `int main(void){return E;}` to IR text

`min.rux` parses a C file with `ccsema.adapter` (rux/ccast, through the model `rux/ccsema/model.rux`), folds the constant
expression of the return with the operators FTLC folds here (int literals, unary minus, `+`, `-`, `*`, 32-bit wrap),
builds one function with one block and one `Ret` in `rux/irlib` (its builder section), and prints it with `ir::print_all`.

Build and run (from the worktree root):

```
export TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-semamodel
/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc --lib=$PWD/rux rux/ccsema/min/min.rux OUT
OUT < rux/ccsema/min/corpus/sum.c
```

Check: `sh rux/ccsema/min/check.sh [LOWER_REF]`. The truth is the lowering-only reference
`/home/nhanjs/projects/ftlc-oc/_run/lower-ref` (rux/ccir-ref/lower-ref): each `corpus/*.c` must print the same bytes and
exit 0. Each `corpus/later/*.c` (a global variable, two functions) and a syntax error must exit 3 with no output.

Constant division is accepted: the parser folds `7 / 2` to 3, as FTLC does, so `corpus/div.c` matches lower-ref. Not in this task: division and remainder of variables, shifts, comparisons, variables and loads, a second function (lower-ref prints
only the functions it reaches from main, and this program refuses two roots), parameters. Those are later tasks.
