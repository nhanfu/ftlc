# ccsema lowering: Tasks 2 to 5 and the function part of Task 9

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
| `lower_assign` | variables: `load`, `store` (with the tbaa id), `incdec` | a new kind of lvalue (a member, a pointer deref): its load and store here; a global is loaded or stored through `GlobalAddr` |
| `lower_init` | globals and string literals (`global_addr`, `str_addr`), zero fill, string bytes and initializer-list element stores | a new kind of initializer here |
| `lower_call` | a call by name with its arguments on the stack: `emit` | calls through pointers, varargs: here |
| `lower_expr` | the one walk over expressions, `expr(n)`: one branch per model kind, the order of evaluation; `cond(n, t, f)` (a branch on a condition: && and \|\| make blocks there) and `conditional_value` (the value of && \|\| ?:, through a temp slot) | a new expression kind: a branch in `expr`. A new condition form: a branch in `cond`. The statements that branch (if, loops) call `cond` for their conditions. |
| `lower_scan` | the pre-pass that makes the temp slots' Allocas before the body (irlib adds only to the block being filled); it mirrors the walk of `lower_stmt` and `lower_expr`, in the same order (a for: init, condition, body, step) | a new statement kind: a case in `scan_stmt`. A kind it does not know refuses. |
| `lower_stmt` | the one walk over statements, `stmt(n)`: one branch per model kind; the control statements (if, loops, switch, case, goto, labels); `cond` is the condition of an if or a loop (lower_expr's `cond`) | a new statement kind: a branch here; its blocks and tables in `lower_flow` |
| `lower_flow` | the control-flow tables of a function, made where FTLC makes them (blocks come from `lower_ctx.new_block`): `br` (no jump after a terminator), the cases and the Switch, labels, break and continue targets, `end_function` (a `Ret 0` in an open block) | a new kind of jump or table here. Make a block where FTLC does: block numbers are creation order. |
| `lower_func` | which functions are printed and in which order (FTLC's reach), and how one function is built: the allocas, the temp slots (`lower_scan`), the Arg and Store of the parameters, the body, the end (`lower_flow::end_function`); then `ir::finish_cfg` (the predecessor lists) | a new function feature (prototypes, parameters of other types, globals as their own step) |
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
- Control flow (Task 5): `if` and `else`, `while`, `do`, `for`, `break`, `continue`, `switch` with `case` and `default`
  (fallthrough as FTLC), `goto` and labels. A statement after a jump starts a new block, and a function whose last block
  is open ends in `Ret 0`.
- Pointers and arrays (Task 6): pointers to integer types, address-of (`&`), dereference (`*`), local arrays (including
  multi-dimensional and arrays of pointers, pointer to array), subscript (on a pointer or an array, either order),
  array-to-pointer decay, pointer arithmetic and difference (scaled by the element size), pointer comparisons
  (unsigned), pointer `++`/`--`, and load/store through a pointer (with pointer tbaa 6).
- Enums, `typedef`, `const` and `volatile` (Task 10): enum constants, enum tags and their underlying integer types
  (`int`, `uint`, `long`, `ulong` by value range); `typedef` chains of scalars and derived types, including local
  typedefs and typedefs of enums; `const` scalar locals with a constant initializer folded at their uses; volatile loads
  and stores through the atomic Syscall, with the truncation and extension of narrower types. Known gaps (ccdifftest
  e2e 05 and 06): a volatile load of a float or double is refused (status 3), because the emitter keeps a Syscall result
  in a general register; a store of a double constant goes through `FMul c, 1.0` (the emitter reads a bare `1` as an
  integer); a volatile store of an integer narrower than 64 bits still writes 8 bytes (the emitter has no width).
- Globals, static locals, initializers and string literals (Task 8): file-scope variables (including `extern`, `static`
  and repeated declarations) and function `static` locals, whose hidden names and global indices follow FTLC's order;
  `GlobalAddr` and `StrAddr` with FTLC's global and string indices; local char arrays from string literals (zero fill
  then byte stores) and local brace initializer lists (zero fill when the list is partial, then scalar stores).
  Global and static initializers are parsed and type-checked into their constant images but emit no function code.

Refused (status 3, nothing printed): `bool` and other non-integer types, `void`, structs, floating point, a unit
without `main`.

## Control flow (Task 5)

The blocks are numbered in the order FTLC creates them, and the printed numbers must match, so each block is made where
`lower.cpp` makes it (`lower_stmt` and `lower_flow`):
- `if`: the then block, the else block (when there is one), then the join; the condition is in the current block.
- `while`, `for`, `do`: the body, the latch (the continue target; it holds the test again), then the exit. A `while` or
  `for` tests its condition in the current block first; a `do` enters the body with a Br.
- `switch`: the exit, one block per `case` or `default` (in source order), then a fresh block for the body. Labels that
  follow each other with nothing between share the block of the first (FTLC's `case_reps`); a `case` label otherwise
  starts its own block. The Switch's targets are block ids; `finish_cfg` makes the predecessor lists from them, and
  skips a case edge that repeats the default's or an earlier case's of the same switch (FTLC links a target once).
- A statement that starts after a jump goes in a new block (FTLC's `terminated()` check; `lower_flow::terminated`).
- `goto` and a label: the block of a name is made at its first mention, forward or backward.
- The predecessor lists are in the order the jumps were made, which `finish_cfg` reads from the instructions in order.

The model's children of the control statements (adapter.rux, `stmt_to_model` and `for_to_model`): an `if` has its
condition, then, and else; a `while` or `do` its condition and body; a `for` always four: the condition, the
initializer, the body, the step, with an Empty node for a missing part (a declared initializer is declared before the
condition is converted, since the condition uses its name, and its Decl node is made after it); a `switch` its operand
and body, then one Case per label (as ccparse prints them; the lowering reads the cases in the body); a `case` its value
(its only child, hidden; a `default` has none); a `goto` and a `label` their name.

Some children are hidden: the model's `ND_HIDE` (made while `G_HIDE` is 1) is set on the else of an if, the step of a for,
a missing part of a for, and a case's value. The lowering reads them; `dump_tree` does not print them, so the tree that
`check.sh` compares with ccparse's expected trees is the one ccparse prints.

Two changes in rux/ccast make these possible (`stmt.rux`; the printer does not print them): a case's value is in its
sx; a goto's and a label's name is the identifier token at their sx (its text is tv and tl of the token).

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
| task2_integers | 22 | 0 | 0 |
| task3_operators | 23 | 0 | 0 |
| task4_locals | 18 | 0 | 0 |
| task5_control | 23 | 0 | 0 |
| task6_pointers | 16 | 0 | 0 |
| task8_globals | 26 | 0 | 0 |
| task10_enum_typedef | 16 | 0 | 0 |

## Limits to know about

- A block that holds only declarations is treated as a declaration list, not a scope (ccast builds `int x, y;` and a
  block `{ int y; }` the same way). A name declared in such a block stays visible after it. Only an invalid program
  can rely on that; the fix is a marker from ccast on the declaration list.
- The program uses 36 of the 64 arenas: ccast 21, irlib 6, the model 8 (its module words share `scm`), lower_ctx 1. A new
  table takes a region of an existing arena (ccsema/README.md, "Regions"), not a new arena.
- Types: the integer types of `lower_types` (char .. unsigned long) and pointers to them (plus arrays of them). Not
  yet: `bool`, floating point, `void`, structs.
- A `?:` or `&&` value of a 64-bit type goes through an 8-byte temp slot typed by its value (`store_temp`, `load_temp`).
