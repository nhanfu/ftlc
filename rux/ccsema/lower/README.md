# ccsema lowering: Task 4 and the function part of Task 9

`lower.rux` reads a C translation unit on stdin, lowers the functions that `main` reaches to IR and prints them in FTLC's
text format, byte for byte what `lower-ref` (rux/ccir-ref/lower-ref) prints after `renum.awk` renumbering. Its input is
the model of `rux/ccsema/adapter.rux` (the parse with rux/ccast); its output is built with the builder of `rux/irlib`.

## The modules and where to add to them

Each module is a file in `rux/ccsema/` named `lower_NAME.rux` (module `ccsema.lower_NAME`, called `lower_NAME::`).
Two agents can each add a construct without editing the same file, as long as each adds to its own module.

| module | what it owns | add here |
|---|---|---|
| `lower_ctx` | the shared state: the current function and block, the handles (an operand: an IR value or an int constant), the call-argument stack, the emit and operand helpers, the block and branch helpers (`new_block`, `set_block`, `br_to`, `cond_br`), `refuse` | new handle kinds, new shared helpers. Don't change a helper's meaning. |
| `lower_arith` | the operators on integers: the IR operation of each model kind (`ir_op`: arithmetic, comparisons, and the unsigned forms through `unsigned_op`), constant folding (`fold`), the binary instruction (`binary`), the unary ones (`unary`: Neg, Not) | a new operator: a row in `ir_op` (and in `fold` if it folds), or a case in `unary`. |
| `lower_types` | the integer types (char .. unsigned long): IR type, memory type, tbaa id, constant values, the conversions (`convert`, `emit_convert`) | a new type or a new conversion rule: here, with a probe against lower-ref |
| `lower_assign` | variables: `load`, `store` (with the tbaa id), `incdec` | a new kind of lvalue (a member, a pointer deref): its load and store here |
| `lower_call` | a call by name with its arguments on the stack: `emit` | calls through pointers, varargs: here |
| `lower_expr` | the one walk over expressions, `expr(n)`: one branch per model kind, the order of evaluation; `cond(n, t, f)` (a branch on a condition: && and \|\| make blocks there) and `conditional_value` (the value of && \|\| ?:, through a temp slot) | a new expression kind: a branch in `expr`. A new condition form: a branch in `cond`. The statements that branch (if, loops) call `cond` for their conditions. |
| `lower_scan` | the pre-pass that makes the temp slots' Allocas before the body (irlib adds only to the block being filled); it mirrors the walk of `lower_stmt` and `lower_expr` | a new statement kind that holds an expression: a case in `scan_stmt`. A kind it does not know refuses. |
| `lower_stmt` | the one walk over statements, `stmt(n)`: one branch per model kind | a new statement kind (if, while, for, return inside control flow): a branch here, and its blocks in a module of its own |
| `lower_func` | which functions are printed and in which order (FTLC's reach), and how one function is built: the allocas, the temp slots (`lower_scan`), the Arg and Store of the parameters, the body; then `ir::finish_cfg` (the predecessor lists) | a new function feature (prototypes, parameters of other types, globals as their own step) |
| `lower.rux` | the program: read, `lower_func::lower_module`, print | nothing, normally |

The order of the evaluation is decided once, in `lower_expr` and `lower_stmt`: the left operand before the right, a call's
arguments in order before the call, the right side of an assignment before its store. The modules below them emit an
instruction for values they are given; they never evaluate a sub-expression themselves. That is what keeps them free of
module cycles (an operator module does not call the expression walk).

## What is lowered now

- the integer types char, short, int, long and their unsigned forms (`long long` is long): literals (with their suffix),
  variables (locals and parameters), declarations with an initializer; assignment (its value is the stored value, not a
  reload); compound assignment (ccast already expands `x op= e` to `x = x op e`); `++` and `--` as prefix and postfix;
  the operators `+ - * / % << >> & | ^` (with constant folding of `+ - *`); the comparisons `== != < <= > >=` (unsigned
  ones by their operands' type); unary `-` and `~`; `!` (a comparison with 0); the comma operator; `&&`, `||` and `?:`;
  casts (ccast inserts the conversions of arithmetic, assignment, call arguments and return values as `N_CAST` nodes;
  `lower_types` lowers each one).
- `&&` and `||` in a condition (`cond`) branch through blocks, as FTLC does; in a value they go through a temp slot
  (`conditional_value`), with the blocks made in FTLC's order (the three blocks, then the condition's).
- calls of functions defined in the unit, with integer arguments and results; expression and return statements; blocks.
- Functions: `main` and what it reaches, in FTLC's order; integer parameters and results.

Refused (status 3, nothing printed): `bool` and other non-integer types, `if`, loops, `switch`, `goto` (they call `cond`
for their conditions), globals, pointers, `void`, a unit without `main`, a function that does not end in a return, a
statement after a return.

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
| folder | same | different | unsupported |
|---|---|---|---|
| task2_integers | 22 | 0 | 0 |
| task3_operators | 22 | 0 | 1 |
| task4_locals | 17 | 0 | 1 |
| task5_control | 0 | 0 | 23 |

The task3 file refused is 15 (an `if` statement); the task4 file is 17 (a `for` loop). Both are control flow, the other agent's.

## Limits to know about

- A block that holds only declarations is treated as a declaration list, not a scope (ccast builds `int x, y;` and a
  block `{ int y; }` the same way). A name declared in such a block stays visible after it. Only an invalid program
  can rely on that; the fix is a marker from ccast on the declaration list.
- The program uses all 64 arenas: ccast 35, irlib 20, the model 8 (its module words share `scm`), lower_ctx 1. A new arena
  must come from an existing one.
- Types: the integer types of `lower_types` (char .. unsigned long). Not yet: `bool`, floating point, pointers.
- A `?:` or `&&` value of a 64-bit type goes through an 8-byte temp slot typed by its value (`store_temp`, `load_temp`).
