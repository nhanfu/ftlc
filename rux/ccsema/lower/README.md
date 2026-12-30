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
| `lower_stmt` | the one walk over statements, `stmt(n)`: one branch per model kind | a new statement kind (if, while, for, return inside control flow): a branch here, and its blocks in a module of its own |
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

Refused (status 3, nothing printed): other types (char, short, long, unsigned: Task 2), `if`, loops, `switch`, `goto`
(Task 5), unary minus and the other unary operators, comparisons, `&&`, `||`, `?:` (Task 3), globals, pointers, a
unit without `main`, a function that does not end in a return, a statement after a return.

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

## Requested changes in rux/ccast (not made here)

The adapter needs three things the committed ccast does not keep. Each one is a few lines in the ccast owner's files; the
adapter refuses the construct until the flag is set (`rux/ccsema/adapter.rux`, `CCAST_*`).

- `CCAST_CALL_NAME`: `expr.rux`, the call node: `ast::new_node(ast::N_CALL, sym::ys_get(fy), sym::yn_get(fy), first)`
  instead of `new_node(N_CALL, 0, 0, first)`. The callee's name is then nv (start) and nl (length). The printer does not
  print a call's name, so the tree output does not change.
- `CCAST_DECL_NAME`: `decl.rux`, `parse_local_decl`: for a declaration without an initializer, `sx` of the S_DECL statement
  is an N_VAR node that names it (`ast::sx_set(d, ast::new_node(ast::N_VAR, sym::ys_get(sym), sym::yn_get(sym), -1))`).
  `sx` is not printed for a declaration, so the tree output does not change.
- `CCAST_STEP`: `expr.rux`, the increment nodes: N_PREINC and N_POSTINC take nv = 1 for `++` and -1 for `--` (the parser
  builds both with 0 now, so `x--` and `x++` look the same).

A copy with the three changes gives the results below; the scratch copy used for them is not committed. Its `ccsema`
check passes all 75 corpus trees, as the committed one does with the flags off.

## Results (run.sh, stdin mode)

| folder | committed ccast (flags 0) | with the three ccast changes |
|---|---|---|
| task4_locals | same=0 different=0 unsupported=18 | same=14 different=0 unsupported=4 |
| task2_integers | same=0 different=0 unsupported=22 | same=1 different=0 unsupported=21 |

The four task4 files unsupported with the changes are 12 (char), 15 (unsigned), 16 (long) and 17 (a `for` loop). The
task2 files are unsupported because they use types other than int, except 01 (return int).

## Limits to know about

- A block that holds only declarations is treated as a declaration list, not a scope (ccast builds `int x, y;` and a
  block `{ int y; }` the same way). A name declared in such a block stays visible after it. Only an invalid program
  can rely on that; the fix is a marker from ccast on the declaration list.
- The arena count of the program is 59 of 64: ccast 28, irlib 20, the model 9, the adapter 1, lower_ctx 1.
- Types are int only: the model's symbols and the lowering take TK_INT. The next type adds its size, its tbaa id and its
  load and store type to `lower_assign` and `lower_func` (alloca size), and its operator types to `lower_arith`.
