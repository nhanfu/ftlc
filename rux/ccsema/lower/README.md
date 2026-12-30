# ccsema lowering: Task 4 and the function part of Task 9

`lower.rux` reads a C translation unit on stdin, lowers the functions that `main` reaches to IR and prints them in FTLC's
text format, byte for byte what `lower-ref` (rux/ccir-ref/lower-ref) prints after `renum.awk` renumbering. Its input is
the model of `rux/ccsema/adapter.rux` (the parse with rux/ccast); its output is built with the builder of `rux/irlib`.

## The modules and where to add to them

Each module is a file in `rux/ccsema/` named `lower_NAME.rux` (module `ccsema.lower_NAME`, called `lower_NAME::`).
Two agents can each add a construct without editing the same file, as long as each adds to its own module.

| module | what it owns | add here |
|---|---|---|
| `lower_ctx` | the shared state: the current function and block, the handles (an operand: an IR value or an int constant), the call-argument stack, the emit and operand helpers, `refuse` | new handle kinds, new shared helpers. Don't change a helper's meaning. |
| `lower_arith` | the binary operators on int: the IR operation of each model kind (`ir_op`), constant folding (`fold`), the instruction (`binary`) | a new operator: a row in `ir_op` and, if it folds, in `fold`. A new type (char, long ...): an `ir_op` row set per type is the next step, see below. |
| `lower_assign` | variables: `load`, `store` (with the tbaa id), `incdec` | a new kind of lvalue (a member, a pointer deref): its load and store here |
| `lower_call` | a call by name with its arguments on the stack: `emit` | calls through pointers, varargs: here |
| `lower_expr` | the one walk over expressions, `expr(n)`: one branch per model kind, the order of evaluation | a new expression kind: a branch here that calls its module |
| `lower_stmt` | the one walk over statements, `stmt(n)`: one branch per model kind; the control statements (if, loops, switch, case, goto, labels) and `cond` | a new statement kind: a branch here; its blocks and jumps in `lower_flow` |
| `lower_flow` | the blocks and jumps of a function, made where FTLC makes them (`new_block`, `br`, `cond_br`, `switch_term`, the label, case and jump-scope tables, `end_function`) | a new kind of jump or table here. Block numbers are creation order, so make a block where FTLC does. |
| `lower_func` | which functions are printed and in which order (FTLC's reach), and how one function is built: the allocas, the Arg and Store of the parameters, the body | a new function feature (prototypes, parameters of other types, globals as their own step) |
| `lower.rux` | the program: read, `lower_func::lower_module`, print | nothing, normally |

The order of the evaluation is decided once, in `lower_expr` and `lower_stmt`: the left operand before the right, a call's
arguments in order before the call, the right side of an assignment before its store. The modules below them emit an
instruction for values they are given; they never evaluate a sub-expression themselves. That is what keeps them free of
module cycles (an operator module does not call the expression walk).

## What is lowered now

- int literals and int variables (locals and parameters); declarations with an initializer; assignment (its value is the
  stored value, not a reload); compound assignment (ccast already expands `x op= e` to `x = x op e`); `++` and `--` as
  prefix and postfix; the int operators `+ - * / % << >> & | ^` (with constant folding of `+ - *`).
- calls of functions defined in the unit, with int arguments; expression and return statements; blocks.
- Functions: `main` and what it reaches, in FTLC's order; int parameters.

Refused (status 3, nothing printed): other types (char, short, long, unsigned: Task 2), unary operators other than a
case's negative constant, comparisons, `&&` and `||` as values, `?:` (Task 3), globals, pointers, a unit without `main`.
Control flow is lowered (Task 5); comparisons are needed by almost every loop and `if`, so until they are, a condition
with one is refused.

## Control flow (Task 5)

The blocks are numbered in the order FTLC creates them, and the printed block numbers must match, so `lower_flow` makes
each block where `lower.cpp` does (see the comments there for each statement):
- `if`: the then block, the else block (when there is one), then the join; the condition is in the current block.
- `while`, `for`, `do`: the body, the latch (the continue target; it holds the test again), then the exit. A `while` or
  `for` tests its condition in the current block first; a `do` enters the body with a Br.
- `switch`: the exit, one block per `case` or `default` (in source order), then a fresh block for the body. Labels
  that follow each other with nothing between share the block of the first (FTLC's `case_reps`); a `case` label
  otherwise starts its own block.
- A statement that starts after a jump goes in a new block (FTLC's `terminated()` check); a function that ends in an
  open block gets `Ret 0` (FTLC's `ret_default`), which is how an `if` with two returns ends.
- `goto` and a label: the block of a name is made at its first mention, forward or backward.
- `&&` and `||` in a condition are jumps (FTLC's `cond`); their value forms are the operators' (Task 3).

The model's children of the control statements (adapter.rux, `stmt_to_model` and `for_to_model`): an `if` has its
condition, then, and else; a `while` or `do` its condition and body; a `for` always four: the initializer, the condition,
the body, the step, with an Empty node for a missing part; a `switch` its operand and body (its cases are found in the
body, not listed); a `case` its value (its only child; a `default` has none); a `goto` and a `label` their name.

Two changes in rux/ccast make these possible (`stmt.rux`; the printer does not print them): a case's value is in its
sx; a goto's and a label's name is the identifier token at their sx (its text is tv and tl of the token).

Irlib builds a block's instructions from the index that is next when the block is made. A block made before the jumps
that reach it gets its first instruction later, so `lower_ctx::emit` sets the block's start at its first instruction.

## The IR FTLC prints, and the rules it follows

Checked against the corpus (`task4_locals`). The rules, in the order they apply:
1. A function: `Alloca` for each parameter, then for each declaration in source order (`i64`, `#4` for an int).
2. `Arg #k` for every parameter, then `Store` of each parameter into its slot with no tbaa (`Store.i32 %slot, %arg`).
3. The body. A variable's load is `Load.si32!t2` and its store `Store.i32!t2`: tbaa 2 on every access to a variable,
   except the parameter's initial store of rule 2, which has none.
4. An assignment stores the value and is that value (no reload); `x++` loads, adds 1 and stores, and its value is the
   loaded old value; `++x` gives the new value. `x--` adds -1.
5. A call: its arguments are evaluated in order, then `Call @name args`.
6. Functions are printed in FTLC's reach order: `main`, then its callees in the order of their calls, with a last-in,
   first-out work list (`lower_func::lower_module`; FTLC's `reach`, lower.cpp:445-459).

## The ccast changes it depends on (made in rux/ccast)

The adapter needs three things from the parser. They are in the tree now, and the adapter's flags are 1 (`CCAST_*` in
`rux/ccsema/adapter.rux`; with a flag at 0 the construct is refused):

- a call's node carries the callee's name: `N_CALL` nv and nl are its start and length in the source (`expr.rux`, only in
  symbol mode; the printer does not print a call's name);
- a bare declaration carries its name and type: `S_DECL` sx is an `N_VAR` node that names it (`decl.rux`; the tree text is
  still `Decl` alone, so typing refuses it, see `rux/ccsema/README.md`);
- `++` and `--` carry their step: `N_PREINC` and `N_POSTINC` nv are 1 or -1 (`expr.rux`).

A fourth change came with the merge: the shift count is converted to int (FTLC's typed dump: `c << n` with a long `n`
gets a Cast to int, `a >> b` with an int `b` gets none), in `make_bin` of `expr.rux`.

## Results (run.sh, stdin mode)

`check.sh` prints one line per folder (`same` equal to lower-ref after renumbering, `different`, `unsupported`):

| folder | same | different | unsupported |
|---|---|---|---|
| task2_integers | 1 | 0 | 21 |
| task3_operators | 5 | 0 | 18 |
| task4_locals | 14 | 0 | 4 |
| task5_control | 6 | 0 | 17 |

The task5 files refused are the ones with a comparison (`<`, `>`, `==` ...) in a condition: the operators of Task 3. With the comparison rows of `lower_arith::ir_op` (Eq 31, Ne 32, Slt 33, Sle 34, Sgt 35, Sge 36)
added locally, all 23 task5 files were the same (the rows are not in the tree; they belong to the operators' task).

The four task4 files refused are 12 (char), 15 (unsigned), 16 (long) and 17 (a `for` loop). The task2 and task3 files are
mostly other types or operators the lowering does not cover yet.

## Limits to know about

- A block that holds only declarations is treated as a declaration list, not a scope (ccast builds `int x, y;` and a
  block `{ int y; }` the same way). A name declared in such a block stays visible after it. Only an invalid program
  can rely on that; the fix is a marker from ccast on the declaration list.
- The program uses all 64 arenas: ccast 35, irlib 20, the model 8 (its module words share `scm`), lower_ctx 1. A new arena
  must come from an existing one.
- Types are int only: the model's symbols and the lowering take TK_INT. The next type adds its size, its tbaa id and its
  load and store type to `lower_assign` and `lower_func` (alloca size), and its operator types to `lower_arith`.
