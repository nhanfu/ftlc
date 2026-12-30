# C semantic analysis and IR lowering in Rux: survey and task plan

Scope: C only. C++ (templates, classes, overloads, lambdas, coroutines, exceptions, library prelude) is left for later.
Reference: FTLC source, read only, at `/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/src`. Line numbers below are in that tree.
The Rux parser is in `rux/ccparse` (`decl/`, `expr/`, `stmt/`); the IR reader and printer are in `rux/irlib/ir.rux` and
`rux/ccir/ccir.rux`. Nothing in the worktree is compiled by this plan.

## 1. What FTLC does, and where

FTLC has no separate semantic pass. The parser builds the typed AST while it reads the tokens: each `Parser` method
checks types, folds constants and inserts implicit conversions as it goes. The output is a `Program` (`front/ast.h:744`) of
`Func` (625), `Var` (414) and `Type` (23) objects, plus `Expr` (509) and `Stmt` (582) trees. Lowering then turns that
`Program` into IR (`ir/lower.cpp`). The IR is printed by `ir/print.cpp`.

Driver order (`driver/main.cpp`):
1. `parse(lx, user_start, cxx)` at 3141 runs `Parser::run` (`front/parser.cpp:8`). Language mode (C or C++) is set in
   `set_lang` (`parser.cpp:1836`); `c_names` (1810) installs the C names.
2. `IR::lower(prog, lo)` at 3234 calls `lower()` (`ir/lower.cpp:3363`), which calls `Lowerer::run` (363).
3. `IR::optimize(mod, opt.opt_level, ...)` at 3293 (`ir/pipeline.cpp:913`). Level 0 takes a short path (935).
4. `--emit-ir` (option at `driver/main.cpp:1089`) prints with `IR::print` at 3312 and exits. So `--emit-ir` output is
   after optimisation, even at `-O0`.

Data flow inside the parser for one C function:
`Parser::run` -> `top_level` (`parse_decls.cpp:5557`) -> `decl_spec` (500) / `decl_spec_impl` (556) for the type words ->
declarator and `function_body` (6741) -> `block` (`parse_stmts.cpp:2880`) -> `statement` (3131) -> `local_decl` (1752) /
`finish_local` (2327) for declarations, and `expression` (`parse_exprs.cpp:9`) for expressions.
Expressions go down `assignment` (183) -> `conditional` (431) -> `binary_expr` (1377) -> `unary` (1444) -> `unary_full` (1536)
-> `postfix_full` (2220). Each level calls a finisher that builds the node and checks it: `finish_binary` (1419),
`binary` (`sema_exprs.cpp:1716`), `finish_unary` (`parse_exprs.cpp:1812`), `finish_cast` (2049), `finish_subscript` (2504).
Constant values come from `const_eval` (`sema_consteval.cpp:2180`) and `const_eval_data` (2235).

Lowering flow: `Lowerer::run` (`lower.cpp:363`) -> `make_ir_function` (670) -> `lower_func` (1057) -> `stmt` (1443) ->
`value` (2867) for expressions, `cond` (2396) for branch conditions, `addr` (2506) for lvalues. Memory access goes through
`load` (1004) and `store` (1024). Variables are slots from `var_slot` (2495), with `new_alloca` (849).

## 2. Files and what they do (C path)

Parser, declarations (`front/parse_decls.cpp`, 9735 lines; C parts only; line numbers from grep, bodies mostly not read):
- 500-1337 `decl_spec`, `decl_spec_impl`: type words, storage classes, qualifiers. 1337 `spec_qualifiers`.
- 1395 `struct_spec`, 1744 `enum_spec`, 2315 `knr_definition` (old-style parameter lists), 2421 `type_name`.
- 2128 `c_undeclared_library_function`, 2177 `c_address_int`, 2112 `constant_int`.
- 5557 `top_level`, 6741 `function_body`, 9719 `c_nested_tags`.
- Not read: any body. Lines 1621-1740 are C++ (out-of-class members), and were skipped.

Expressions (`front/parse_exprs.cpp`, 5926 lines):
- 9 `expression`, 36 `c_check_read_only`, 183 `assignment`, 431 `conditional`, 1377 `binary_expr`, 1419 `finish_binary`.
- 1444 `unary`, 1484 `arith_conversion` (usual arithmetic conversions), 1536 `unary_full`, 1812 `finish_unary`.
- 2049 `finish_cast`, 2177 `postfix`, 2187 `postfix_field`, 2209 `field_of`, 2220 `postfix_full`, 2504/2516 `finish_subscript`.
- 5822 `c_stdbit`. Not read: the bodies from 2530 on, beyond names.

Expression sema helpers (`front/sema_exprs.cpp`, 2993 lines):
- 10-120 node constructors (`mk`, `un`, `bin`, `var_ref` at 107), 221 `comma`, 227 `c_const_result`.
- 235 `call` (argument checks), 388 `pack_varargs`, 469 `addr_of`, 521 `c_const_obj`, 533 `is_lvalue_expr`.
- 628 `narrows` (implicit narrowing), 798 `same_type`, 1716 `binary` (operator typing and folding), 1937 `c_declares_const`.
- Not read: 1495-1716 bodies, 1964-2993.

Initialisers (`front/parse_init.cpp`, 888 lines):
- 202 `initializer`, 307 `fill_aggregate`, 387 `elem_init`, 436 `apply_desig`, 609 `c_constexpr_exact_check`.
- 625 `check_init` (conversion of an initialiser to the object type), 744 `write_const` (bytes of a static initialiser), 823 `write_scalar`.

Constant evaluation (`front/sema_consteval.cpp`, 2403 lines): 2167 `int_binop`, 2180 `const_eval`, 2203 `const_value`,
2235 `const_eval_data` (static data image), 2256 `const_eval_into`. Only these were read.

Statements (`front/parse_stmts.cpp`, 4931 lines; C parts):
- 8 `mk_stmt`, 17 `expr_stmt`, 1752 `local_decl`, 2168 `declared_type`, 2327 `finish_local` (initialisers, VLAs),
  2780 `scope_vars`, 2880 `block`, 3131 `statement`, 3140 `c_block_edge`.
- Not read: the bodies of if, while, for, switch, goto and return parsing; the asm code (40-1091) is out of scope.

Types (`front/types.cpp`, 657 lines): 182 `basic`, 190 `init` (builtin types), 241 `ptr`, 274 `qual`, 315 `array`,
378 `func`, 555 `str` and 590 `display` (names for messages). `front/ast.h`: `TypeKind` at 11, `Type` at 23, `Var` at 414,
`Expr` at 509, `Stmt` at 582, `Func` at 625, `Program` at 744.

C compatibility and checks (`front/lint.cpp`): 268 `c_types_compatible`, 313 `c_compatible`, 399 `c_ptr_conv_check`.
`front/sema_arith_ext.cpp:661` `c_constexpr_overflow_check`.

Lowering (`ir/lower.cpp`, 3370 lines; the whole file was not read):
- 23-357 layout helpers (`vector_object_align` 80, `flatten_ret` 120, `sysv_classify` 191), section placement 297-357.
- 359 `class Lowerer`, 363 `run`, 670 `make_ir_function`, 735 `func_of`, 1057 `lower_func`, 1210 `debug_vars`.
- 1443 `stmt`, 1603 `loop`, 1658 `switch_stmt`, 1731 `decl`, 1851 `try_stmt`.
- 1004 `load`, 1024 `store`, 2077 `init_list`, 2121 `copy`, 1950-2075 bit-field access.
- 2396 `cond` (short-circuit branches), 2506 `addr`, 2554-2735 undefined-behaviour checks (`ub_*`, only when ubsan is on).
- 2792 `convert` (scalar conversions), 2867 `value` (the big expression switch, to about 3227), 3319 `conditional_value`.
- 3363 `lower()`, 3365 `report_undefined`.
- Not read: 2132-2344 `vector_builtin`, 3228-3370 beyond the names.

IR definition and printer: `ir/ir.h` (858 lines; opcode list `FTL_IR_OPS` at 23), `ir/builder.h` (112 lines, not read),
`ir/print.cpp` (191 lines; `print` at 31 and 35; not read in full). Passes in `ir/` are not part of this plan.

Rux side that exists:
- `rux/ccparse/decl/decl.rux` (1786 lines), `rux/ccparse/expr/expr.rux` (991), `rux/ccparse/stmt/stmt.rux` (1278): parser
  ports for subsets of C. Their headers say which subsets; only the headers were read.
- `rux/ccparse/ref/dump.cpp` and `build.sh`: FTLC's own parser, built from `unity.cpp`, prints each function body as a tree
  of `KIND[ VALUE|NAME] : type` lines. This is the AST reference.
- `rux/ccparse-corpus/` (`corpus/`, `expected/`, `check.sh`, `run.sh`): C inputs with expected AST trees.
- `rux/ccir/ccir.rux` and `rux/irlib/ir.rux` (2556 lines): read and print FTLC's IR text byte for byte.
- `rux/ccir-ref/irpass_ref.cpp`: FTLC built from source, with `IR::optimize` renamed and replaced, so it can stop at one pass
  and print before and after. This is the pattern for a lowering-only reference.

## 3. How each stage is checked against FTLC

- Parsing and typed AST (stage 1): existing reference `rux/ccparse/ref/build.sh` plus `dump.cpp`. Expression nodes print
  their type, so the type of each expression is already compared. Nothing new is needed.
- Types, symbols and constant values (stage 2): no FTLC dump exists for them. New reference needed: `rux/ccsema/ref/`
  (`rux/ccsema/ref/`), built the same way as `ccparse/ref`, from `unity.cpp` with `main` renamed. After the parse it prints
  every `Func` (name, type, linkage), `Var` (name, type, size, align, const value) and `Type` as text. The output format is
  ours; the test is that the Rux output matches the reference for the same input.
- IR lowering (stage 3): `--emit-ir -O0` runs the optimiser at level 0, which still rewrites switches, folds constant
  conditions and scans calls (`pipeline.cpp:935-`). So it is not a pure lowering reference. Use a new reference tool
  `rux/ccir-ref/lower-ref/` that copies the `irpass_ref.cpp` trick: rename `IR::optimize`, call `IR::lower` and
  `IR::print` and nothing else. Build it from source, one build at a time (the build needs about 5.5 GB).
- End to end: `ftlc --emit-ir -O0 FILE.c` for the final comparison, and the lower-only reference for every intermediate step.
- Unknown until checked: whether FTLC's `--emit-ir` output for a small program also prints runtime or library functions
  (the driver reads a runtime source, `driver/main.cpp:2996`). The first task must find this out, and the comparison must
  filter those functions out or print only the user's functions.
- Every task adds a corpus folder with an input `.c` file, the reference output and a `check.sh` in the style of
  `rux/ccparse-corpus/check.sh`.

## 4. Shared module, written first

Task 0 (one agent, before any other task that uses types or symbols): `rux/ccsema/model.rux`, a Rux module (like
`rux/irlib/ir.rux`) that holds:
- the type table: one record per type with kind (the `TypeKind` values in `ast.h:11`), size, align, sign, base, element
  count, parameter list and qualifiers (the fields of `Type` at `ast.h:23`, only those the C path uses);
- the symbol table: names, scope stack, and a record per `Var` and `Func` (ast.h 414 and 625);
- the annotations on expression nodes: type index, value category (lvalue, rvalue), constant value flag and value;
- the node accessors: kind, children and value of a node, read from the AST the parser port produces.
- a dump routine, so each stage prints the same text for the reference checks.

Rules for the shared module: no stage copies a type or symbol helper; a stage asks the module. Only Task 0 edits it.
A change to it goes through the owner of Task 0. The AST node layout is taken from whichever parser module exists when Task 0
starts (`rux/ccparse` now; `rux/ccast` once the other agent finishes unifying it). Task 0 writes an adapter so the rest
does not depend on which one is used.

Test for Task 0: `sh rux/ccsema/check.sh` reads one file and prints the type table, symbols and dump again, the same bytes
for every input.

## 5. Tasks, one agent each

Each task lists inputs (what it reads), outputs (what it writes), files to create, its dependencies and its test. Tasks
marked "parallel with" can run at the same time as the listed ones once their dependencies are done.

Task 1, the smallest path: `int main(void){return 1+2;}` to IR text.
- Inputs: FTLC `front/parse_decls.cpp:5557` (top_level), `:6741` (function_body), `parse_stmts.cpp:3131` (statement, return
  only), `parse_exprs.cpp:9-1812` and `sema_exprs.cpp:1716` (binary), `types.cpp:190` (int), `ir/lower.cpp:363-1057, 2867`.
- Outputs: the IR text for the file, compared with the reference, and the lowered module as a Rux value.
- Files: `rux/ccsema/lower_min.rux` (or a program `rux/ccsema/min/min.rux`), `rux/ccsema/min/corpus/`, `check.sh`.
- Depends on Task 0 and on the lower-only reference tool (Task 0b below).
- Test: IR text equal to `--emit-ir -O0` filtered, and equal to the lower-only reference.

Task 0b (parallel with Task 0): the reference tools. `rux/ccsema/ref/` (typed symbol dump) and `rux/ccir-ref/lower-ref/`
(lowering only). Inputs: FTLC source tree, `rux/ccparse/ref/build.sh`, `rux/ccir-ref/irpass_ref.cpp`. Outputs: two binaries
and a note in each README on how to build and run them. Also records the answer to the runtime-function question above.

Then, after Task 1 has passed:

Task 2, integers and the usual conversions: `char`, `short`, `int`, `long`, signed and unsigned.
- Inputs: `decl_spec_impl` (`parse_decls.cpp:556`), `arith_conversion` (`parse_exprs.cpp:1484`), `convert` (`lower.cpp:2792`),
  `narrows` (`sema_exprs.cpp:628`).
- Depends on Task 1. Parallel with Tasks 3, 4, 5.
- Test: corpus of integer expressions, comparison with the AST dump and the lower-only reference.

Task 3, all binary and unary operators on integers, and comparisons and `&&` / `||` (short circuit in `cond`, `lower.cpp:2396`).
- Inputs: `sema_exprs.cpp:1716` (binary), `parse_exprs.cpp:1377-1444`, `lower.cpp:2843` (`arith_op`), `:2344` (`cmp_op`), `:2396`.
- Depends on Task 1. Parallel with Tasks 2, 4, 5.
- Test: operator corpus, compared with both references.

Task 4, local variables and assignment, including compound assignment and `++` / `--`.
- Inputs: `local_decl` (`parse_stmts.cpp:1752`), `finish_local` (2327), `declared_type` (2168), `add_local` (1413),
  `assign_expr` (`parse_exprs.cpp:328`); lowering `decl` (`lower.cpp:1731`), `var_slot` (2495), `new_alloca` (849),
  `zero_points` (1292).
- Depends on Task 1. Parallel with Tasks 2, 3, 5.

Task 5, control flow: `if`, `else`, `while`, `do`, `for`, `break`, `continue`, `switch`, `case`, `default`, `goto`, labels.
- Inputs: the statement parser (`parse_stmts.cpp` 3131 onward; the bodies of these were not read and must be read by the
  agent), lowering `stmt` (`lower.cpp:1443`), `loop` (1603), `switch_stmt` (1658), `switch_term` (1632), `computed_goto` (1546).
- Depends on Task 1 and Task 4 (loops need variables). Parallel with Task 3.

Task 6, pointers, address-of, dereference, arrays and subscript (decay of arrays to pointers).
- Inputs: `addr_of` (`sema_exprs.cpp:469`), `finish_subscript` (`parse_exprs.cpp:2504-2516`), `postfix_full` (2220),
  lowering `addr` (`lower.cpp:2506`), `load` (1004), `store` (1024), `offset` (2113).
- Depends on Tasks 2 and 4.

Task 7, structs and unions: declaration (`struct_spec`, `parse_decls.cpp:1395`), member access (`field_of` 2209), layout
(`lower.cpp:92-120`), initialisation (`fill_aggregate`, `parse_init.cpp:307`; `init_list` `lower.cpp:2077`), bit-fields
(`lower.cpp:1950-2075`).
- Depends on Tasks 4 and 6. Bit-fields can be a later sub-task.

Task 8, global variables and static initialisers: `check_init` (`parse_init.cpp:625`), `write_const` (744), `const_eval_data`
(`sema_consteval.cpp:2235`), section placement (`lower.cpp:297-357`), `Lowerer::run` global part (363-).
- Depends on Tasks 2 and 6.

Task 9, functions and calls: prototypes, parameters, returns of scalars and structs, `call` (`sema_exprs.cpp:235`),
`pack_varargs` (388), `knr_definition` (`parse_decls.cpp:2315`), `c_undeclared_library_function` (2128), lowering of calls in
`value` (`lower.cpp:2867`) and `register_args`-like parameter handling in `make_ir_function` (670).
- Depends on Tasks 4 and 6. Parallel with Tasks 7 and 8.

Task 10, enums, `typedef`, `const` and `volatile` (`enum_spec` 1744 in parse_decls; `c_check_read_only`,
`parse_exprs.cpp:36`; `c_declares_const`, `sema_exprs.cpp:1937`; `qual` in `types.cpp:274`).
- Depends on Task 2. Parallel with Tasks 5-9.

Task 11, floating point: `float` and `double` types, arithmetic and conversion (`lower.cpp` `fconst` 810, `FAdd` etc. in
`ir.h`, `convert` 2792).
- Depends on Tasks 2 and 3.

Task 12, constant expressions: `const_eval` (`sema_consteval.cpp:2180`) for array sizes, `case` labels and `static_assert`
(`parse_decls.cpp:2192`); `c_constexpr_exact_check` (`parse_init.cpp:609`).
- Depends on Tasks 2 and 3.

Task 13, the rest of the C checks: `c_compatible` (`lint.cpp:313`) and pointer conversion (399), and the diagnostics.
Diagnostics are the last task because the tests compare output, not messages.
- Depends on Tasks 6 and 9.

Not in any task: the preprocessor (`rux/pp` already exists; this plan assumes its output is fed in), the lexer, C++, the IR
passes, the object-file writers, and undefined-behaviour checks (`lower.cpp:2554-2735`), which are a separate later task.

Parallel groups after Task 1: {2, 3, 4, 10 after 2}; then {5, 6 after 2 and 4}; then {7, 8, 9}; then {11, 12}; then {13}.

## 6. Shared rules for all tasks

- Each agent works in its own folder under `rux/ccsema/`. Only Task 0 writes `rux/ccsema/model.rux`.
- Each agent runs the lower-only reference and the AST reference on its corpus before reporting success.
- Build with `ruxc` into a private temporary directory (`TMPDIR` set per agent, as in `rux/irlib/README.md`).
- Rux limits to keep in mind (from `rux/irlib/README.md`): at most 4 parameters per function and 48 record fields;
  `&&` and `||` evaluate both sides, so a side effect on the right side always runs.
- The headers of `rux/ccparse/{decl,expr,stmt}` say which subset each port covers; a task must not extend another
  task's port.

## 7. What was not read

- All of C++ sema: `sema_classes.cpp`, `sema_templates.cpp`, `sema_overload.cpp`, `sema_lambdas.cpp`, `sema_deduce.cpp`,
  `sema_funcptr.cpp`, `sema_coroutines.cpp`, `sema_exceptions.cpp`, `sema_contracts.cpp`, `sema_library.cpp`, `sema_partial_order.cpp`.
- Preprocessing and lexing: `preprocess.cpp`, `lexer*.cpp`, `include_expand.cpp`, `predef.cpp` (only the grep names).
- `front/parser_impl.h` (5952 lines) and `parser_state.cpp`: only the struct names and `Decl`/`DeclSpec` (89, 383) were seen.
- `warnings.cpp`, `lint.cpp` except the C compatibility functions, `diagnose.cpp`.
- `ir/builder.h`, `ir/print.cpp` bodies, `ir/ir.h` beyond the opcode list, all IR passes.
- The bodies of every parser and lowering function listed above. The line numbers come from `grep` of the definitions;
  the function bodies were not read, so what each function does is taken from its name and neighbours and must be checked by the task that uses it.
- The existing Rux port files beyond their headers, and the other agent's `rux/ccast` work (it does not exist in this worktree).
- No build or run was done; no claim here is tested.

## 8. Open questions

- Does `--emit-ir` print runtime or library functions for a small C file? (Task 0b answers this.)
- Should the typed AST come from `rux/ccparse` or the unified `rux/ccast`? (Task 0 decides after the other agent is done.)
- Should the lower-only reference be part of `rux/ccir-ref` or its own folder? Recommendation: its own folder, `rux/ccir-ref/lower-ref/`.
