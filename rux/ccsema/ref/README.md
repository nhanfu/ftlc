# Typed symbol dump (reference for `rux/ccsema`)

FTLC's own parser, run on one C file, printed as text: the struct types, the user file's global variables and
functions (with parameters and locals), and the expression tree of each function body with each expression's type
and value category. It is the reference for the Rux semantic port's symbol and type tables (`rux/ccsema`, Task 0b in
`rux/ccsema-plan/PLAN.md`). It models its layout on `rux/ccparse/ref`.

Status: the code was written and checked by reading against the FTLC headers. It has NOT been compiled or run. The
coordinator builds it. Any name that fails to compile is a bug in `dump.cpp`, not in FTLC.

## Files

- `dump.cpp`: the tool. It includes FTLC's `src/unity.cpp` with `main` renamed.
- `build.sh`: builds it. `sh build.sh FTLC_SRC_TREE OUT_BINARY`. FTLC_SRC_TREE is the read-only FTLC tree
  (`/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base`). Use a private temporary directory for OUT_BINARY.
- `tests/*.c`: inputs, from trivial to structs, arrays, pointers, globals and functions. They are plain C without
  `#include`. There are no expected outputs yet: the coordinator generates them with the tool.

Run: `OUT_BINARY FILE.c > OUT.txt`. The tool exits 2 on bad arguments or if the file cannot be read. The output goes to stdout.

## What is printed

Only the user's file is described. A global or function is printed only if its location maps to the path given on
the command line (`diag_line_file`, from the lexer's line table). Runtime, prelude and header declarations are not
printed. Functions with a name starting with `__ftl_` and globals with such a name are skipped.

The output always has three sections, in this order, each with its header line even when empty:

```
types
<struct table lines>
globals
<global lines>
functions
<function blocks>
```

Every line ends in a single `\n`. Fields are separated by single spaces. Nested lines are indented by two spaces per
level.

### Type strings

A TYPE is written exactly by these rules (`type_str` in `dump.cpp`):

- A const or volatile qualifier on the type itself comes first, as `const ` and/or `volatile ` (in that order).
- Then the core:
  - `void`, `bool`, `char`, `uchar`, `short`, `ushort`, `int`, `uint`, `long`, `ulong`, `float`, `double`, `string`,
    `tparam`, `dep`. An integer that is an enum is written `enum(KIND)`, e.g. `enum(int)`.
  - `ptr(` then, if the pointee is qualified, `const ` and/or `volatile ` then the pointee TYPE, then `)`. Example:
    `ptr(const char)`.
  - `array(N,TYPE)`, where N is the element count in decimal, or `?` if the count is unknown. Example: `array(4,int)`.
  - `func(P1,P2,...)->RET`. The parameters are separated by `,` with no spaces. A variadic function adds `,...` after
    its parameters (or `...` alone when it has none). Example: `func(int,int)->int`, `func()->void`, `func(int,...)->int`.
  - `struct TAG` (or `union TAG` for a union), where TAG is the struct's tag, or `#K` for an anonymous struct (a tag of `__anon_struct`, or one
    starting with `__anon`, counts as anonymous). K is the struct's index in the struct table (see below).
  - `ref(TYPE)` and `struct ?` (a struct type without a definition, not expected in C).
  - `none` for a missing type (a null pointer).

Typedef names are not kept by FTLC's types, so they never appear: a typedef prints the type it names.

### Struct table

Each struct type that the printed symbols reach gets one entry, numbered 0, 1, 2 ... in the order it is first met.
Order: the globals in FTLC's `prog.globals` order, then the functions in `prog.funcs` order. For each function, its
type, its parameters, its locals and then the body are printed in this order. When a struct is met inside a type
string, it is added to the table at that point. After all globals and functions are printed, each table entry is
printed in order, and printing its fields can add more entries, which are printed after it.

An entry is two lines (the field lines follow the header):

```
struct TAG size S align A fields N        (union TAG for a union)
  field NAME TYPE offset O bits W
```

- `S` and `A` are the size and alignment FTLC gives the struct type.
- `N` is the number of fields. One `field` line follows per field, in order. A field with no name prints `-`.
- `O` is the field's byte offset. `W` is its bit width, 0 for a field that is not a bit-field.
- TAG is the tag, or `#K` for an anonymous struct, as in the type strings. Two different structs with the same tag
  print the same name twice. This limitation is accepted; the test corpus does not use it.

If there are no structs, the section is just the `types` header.

### Globals

For each global variable of the user's file (in FTLC's `prog.globals` order), two lines:

```
global NAME TYPE size S align A def|decl init 0|1
  data HEX
```

- `S` is the size of the type. `A` is the variable's own alignment if it is set, else the type's alignment.
- `def` if the variable's `undefined` flag is clear, `decl` if it is set (an `extern` declaration).
- `init 1` if FTLC's `has_init` flag is set, else `init 0`.
- HEX is the variable's data bytes as lowercase hex, two digits per byte, no spaces. It is empty when there are no
  bytes (a line `  data` with nothing after it). Bytes are what FTLC's `Var::data` holds after parsing; if FTLC fills
  it later, the field is empty here.
- Relocations (`Var::relocs`) and `const_value` are not printed.

### Functions

For each function of the user's file (in FTLC's `prog.funcs` order), a block:

```
func NAME TYPE def|decl static|external
  param NAME TYPE
  local NAME TYPE
  <body tree>
```

- `def` when the function has a body, `decl` otherwise. `static` if FTLC's `is_static` flag is set, else `external`.
- One `param` line per parameter, in order. A parameter with no name prints `-`.
- One `local` line per local variable: FTLC's `locals` list with the parameters removed. Locals keep FTLC's order.
- The body tree is printed only for `def`. It starts at level 1 (two spaces) and each level down adds two spaces.

### Statement lines

One line per statement, named by kind: `Block`, `Expr`, `Decl`, `If`, `While`, `DoWhile`, `For`, `Return`, `Break`,
`Continue`, `Switch`, `Case`, `Empty`, `Try`, `Goto`, `Label`. A `Decl` line adds the declared name: `Decl NAME`.
Children follow in this order, each one level deeper: the statement's expression, its `init` statement, its `body`
statement. Then, when they apply: an `Else` line with the else statement under it one level deeper again, a `Step`
line with the step expression under it, and a `Value N` line for a `Case` (its case value). Then the list items of
a `Block`, `Switch` or `Try`.

Labels and goto targets are not printed beyond the kind name.

### Expression lines

One line per expression node, indented by its depth:

```
KIND[ VALUE][ NAME] : TYPE CATEGORY
```

- `KIND` is FTLC's `ExprKind` name, e.g. `Int`, `Var`, `Add`, `Call`, `Cast`, `StmtExpr`.
- For `Int`, VALUE is the integer, in decimal with a `-` sign if negative.
- For `Float`, VALUE is the 64-bit pattern of the `double`, as 16 lowercase hex digits. Example: `Float 3ff0000000000000`.
- For `Var`, NAME is the variable's name. For `FuncRef`, NAME is the function's name.
- TYPE is the type string of the expression's `ty`.
- CATEGORY is one of `lvalue`, `xvalue`, `prvalue`:
  - `xvalue` when the expression's `xvalue` flag is set;
  - otherwise `lvalue` when `Expr::is_lvalue()` is true (a `Var` or `Deref` that is not a comma expression, or a `Member`);
  - otherwise `prvalue`.

Children are printed in FTLC's dump order (the same walk as `rux/ccparse/ref/dump.cpp`): a `Cast` prints its operand
only; a `StmtExpr` prints its statement; a `Call`, `InitList`, `Syscall` or `Fma` prints its argument list; a `Cond`
prints its operands `a`, `b`, `c`; any other expression prints `a` and then `b` when they exist. A missing child
prints `null`.

## Limits

- Typedef names, enum constants, and the initialiser expressions of globals are not printed.
- Labels, goto targets, and the `const_value` of a global are not printed.
- Relocations of a global are not printed.
- Static locals are printed as globals only if FTLC lists them in `prog.globals`.
- A type or expression that comes from a prelude helper can appear in the struct table; it is printed as it is.
- Whether `diag_line_file` maps the user file's lines to the same path string as the command-line argument has not
  been confirmed by running. If the globals and functions sections come out empty for a file that has symbols, that
  check is the first thing to look at (the `in_user_file` function in `dump.cpp`).
