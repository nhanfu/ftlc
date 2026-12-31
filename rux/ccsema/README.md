# ccsema: the shared module of the C semantic analysis

The state that every later C semantic stage uses: the typed AST, the types, the symbols and scopes, the annotations on
expression nodes, and the dump that prints them. Written under `rux/ccsema/` only. It is the module described in
`rux/ccsema-plan/PLAN.md`, section 4. Only Task 0 edits `model.rux`; a change to it goes through the owner of Task 0.

Files:
- `model.rux`: the module `ccsema.model` (storage, types, symbols, scopes, nodes, text, the dump). Calls are `model::NAME`.
  Added for the lowering: a symbol's `SY_SLOT` (its stack slot), a function's parameters (`fn_first_param`,
  `fn_nparams`), an increment node's step (`nd_step`). A name is printed in the dump for a variable and a function only.
- `adapter.rux`: the module `ccsema.adapter`. Parses a C translation unit with the parser in `rux/ccast` and builds the
  model's AST from it (`adapter::read_unit`): the parameters and declarations as symbols, each variable resolved to its
  symbol. This is the only file that knows ccast's node layout. Three constants (`CCAST_CALL_NAME`, `CCAST_DECL_NAME`,
  `CCAST_STEP`) refuse the constructs whose names or steps ccast does not keep yet (lower/README.md lists the changes).
- `tree.rux`: the program. Reads a C file on stdin, annotates the integer literals, prints the tree and the tables.
  The tree output has the names of variables and functions only, as ccparse's dump does.
- `selftest.rux`: the program that drives the constructors, scopes and symbol table, which `tree.rux` does not use.
- `check.sh`: the test (below).
- `min/`: Task 1, `int main(void){return E;}` to IR text, built on this module and on `rux/irlib` (see `min/README.md`).
- `lower_*.rux` and `lower/`: the lowering of Task 4 and the function part of Task 9 (see `lower/README.md`): one module per
  construct, and the program `lower/lower.rux`.
- `lower_init.rux`: the lowering of globals, string literals and local initializer lists (Task 8); the model symbol's
  `SY_GID` is its FTLC global index and a string node carries its FTLC string index and bytes.
- `layout.rux`: the module `ccsema.layout`. Sizes, alignments and member offsets of the struct and union types, on top of
  `ccsema.model` (each struct is a model record). It does not change `model.rux`.
- `layout_tool.rux`: the program that reads struct text and prints the laid-out struct entries.
- `layout_check.sh`: the check of the layout against FTLC (below).

## Build and run

Run from the worktree root. `--lib` is the folder that holds `ccsema/`, `ccast/` and `irlib/`.

```
export TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-semamodel   # a private directory
RUXC=/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc
$RUXC --lib=$PWD/rux rux/ccsema/tree.rux OUT
OUT < FILE.c
sh rux/ccsema/check.sh
```

Exit status of `tree`: 0 printed; 3 the C parser does not cover the input (nothing printed); 4 a table is full; 1 a read
or write error. Anything the parser does not cover ends the program with status 3 from the parser itself.

## Output of `tree`

1. The tree, one node per line in creation order (preorder), in the format of ccparse's dump: `KIND[ VALUE|NAME][ : TYPE]`,
   two spaces per depth. A function is `func NAME` at depth 0, its body under it. The tree part is the corpus expectation
   `rux/ccparse-corpus/expected/NAME.expected`.
2. `; types`: one line per type record: `type T KIND size S align A signed G [base B] [count N] [params P...]`.
3. `; symbols`: one line per symbol: `sym S NAME KIND scope D global G ty T`. Each function is a symbol at file scope.
4. `; annotations`: one line per node with a category, a constant or a symbol: `ann N cat C [const V] [sym S]`.
   `N` is the node's position in the tree (creation order). `V` is the constant value (printed after `const`).

## Public functions of `ccsema.model`

Source text and words
- `src_read() -> i64`: reads all of stdin into the text area (program needs `cap STDIO`). Exit 4 when it does not fit.
- `src_at(i) -> i64`: byte `i` of the text area, 0 outside.
- `text_begin() -> i64`, `text_put(c) -> i64`: append a byte to the text area; `text_begin` is the offset where the next
  text starts. A program copies names from another module's tokens with these.
- `gl_get(g)`, `gl_set(g, v)`: module words `G_*`.
- `reset() -> i64`: clears the module and makes the basic types (records 0..11). Call it first.
- `kind_by_name(off, n) -> i64`: the `NK_*` kind of the word `src[off..off+n)`, or -1.

Lists in the data group `md0` (names are printed from these)
- `list_find`, `list_start`, `list_end`, `out_item`: items of a `|` separated list.
- `src_same(a, na, b, nb)`, `src_same_data(doff, soff, n)`: byte comparisons.

Nodes (the AST; creation order is preorder when the adapter builds them)
- `nd_add(parent, kind, toff, tlen) -> n`: appends a node as the last child of `parent` (-1 for a root). The name is
  `src[toff..toff+tlen)` (`tlen` 0 for none). -1 when full.
- `nd_count()`, `nd_kind(n)`, `nd_parent(n)`, `nd_first(n)`, `nd_next(n)`, `nd_depth(n)`: the structure. `first` and `next`
  give the children in order (-1 at the end).
- `nd_txt_off(n)`, `nd_txt_len(n)`: the name (length 0 for none).
- `nd_has_val(n)`, `nd_val(n)`, `nd_set_val(n, v)`: the value of a number (`Int`).
- `nd_ty(n)`, `nd_set_ty(n, t)`: the type record of the node (-1 for none).
- Annotations: `nd_cat(n)`, `nd_set_cat(n, c)` (`CAT_NONE`, `CAT_RVALUE`, `CAT_LVALUE`); `nd_is_const(n)`,
  `nd_cval(n)`, `nd_set_const(n, v)`; `nd_sym(n)`, `nd_set_sym(n, s)`.

Types (records 0..11 are the basic types; a type is a record index)
- `ty_count()`, `ty_kind(t)`, `ty_size(t)`, `ty_align(t)`, `ty_signed(t)`, `ty_base(t)`, `ty_count_of(t)`,
  `ty_nparams(t)`, `ty_param(t, k)`: the fields. A kind is a `TK_*` value (the FTLC TypeKind order).
- `ty_ptr(base)`, `ty_array(base, count)`: interned (the same record for the same kind, base and count; count -1 is an
  array of unknown size).
- `ty_func_new(ret)` then `ty_func_param(t, p)` for each parameter, before any other function type is made.
- `ty_named(off, n) -> t`: the type for a word of the dump (`int`, `ptr`, `struct` ...), -1 when unknown.
- `ty_intern`, `ty_add`, `ty_layout`: used by the above. Sizes are for LP64 and are not yet compared with FTLC; that is
  Task 2's check. Struct layout is left for Task 7 (it stays 0 / 1).

Symbols and scopes
- `sym_declare(off, n, kind, ty) -> s`: declares a name in the current scope; -1 when the name is already declared there.
  Kinds: `SYK_VAR`, `SYK_PARAM`, `SYK_FUNC`.
- `sym_lookup(off, n) -> s`: the innermost visible symbol with that name, or -1.
- `scope_push() -> i64`, `scope_pop() -> i64`, `scope_depth()`: nested scopes; a popped scope's symbols stop being visible
  but stay in the table (the dump prints them).
- `sy_count()`, `sy_get(s, f)`, `sy_set(s, f, v)`, `sy_add(...)`: the symbol records (`SY_*` fields).

Output
- `out_byte(c)`, `out_src(off, n)`, `out_data(off, n)`, `out_num(v)`, `out_flush()`: the buffer and its writes.
- `dump_tree()`, `dump_types()`, `dump_syms()`, `dump_anns()`, `dump_all()`: the sections above.

## Public functions of `ccsema.adapter`

- `read_unit() -> i64`: `model::reset()`, then parses the translation unit on stdin with `ccast` and builds the model.
  It is ccast's `unit::run` (rux/ccast/unit.rux) with one change: a function body goes into the model instead of being
  printed. The file-scope loop is copied (`parse_external`); keep it in step with `unit.rux`.
- Node kinds: each ccast expression kind (`N_*`) and statement kind (`S_*`) maps to a model `NK_*` kind (`expr_nk`,
  `stmt_nk`); a kind with no mapping ends the program with status 3.
- Every expression node has type int (ccast is int only) and its name, if any, is copied into the model's text.

## Test: `check.sh`

- Builds `tree.rux`. For every `rux/ccparse-corpus/corpus/*.c` that the C parser covers (status 0): the tree part of the
  output (the lines before `; types`) equals `rux/ccparse-corpus/expected/NAME.expected`, and a second run gives the same
  bytes. Files the parser does not cover (status 3) are counted as unsupported.
- Four inputs the parser must refuse: status 3 and nothing printed.
- `selftest` must print the values worked out by hand.

Last run (the CCAST flags are 1): 79 passed (the corpus trees that the parser covers and that match, a second run, and the
self-test), 4 inputs rejected, 86 corpus files unsupported (status 3), 0 failed.

## Limits and rules

- Rux limits: at most 4 parameters per function and 48 record fields; `&&` and `||` evaluate both sides. Records are 16
  words wide; every index is masked to its arena.
- The lowering program uses 36 of the 64 arenas (ccast 21, irlib 6, the model 8, lower_ctx 1). A new table does not need
  a new arena: see "Regions" below. Check the count before adding an arena.

## Regions: a new table without a new arena

Rux allows 64 arenas in a program, so a module puts related tables in one arena. Each table is a region of it: a run of
words that starts at a base constant. The arena is declared once with the sum of the sizes, and the base of each region
is a `const` after it:

```
arena ndrec: i64 len 32768
const NR_NK = 0        # region of the node kinds: 4096 words
const NR_NV = 4096
...
const NR_NT = 28672    # the last region: 4096 words
```

An access adds the base to the index and keeps the index's own bound (the mask or the guard the table already had):
`ndrec[(NR_NA) + (i & 4095)]`. The bound proof still has to hold for the whole arena, so the region is always inside
it; the base must be a constant.

To add a table to a module that already has an arena of the same element type (i64 or u8):

1. Give it a region at the end: `const XX_NEW = <sum of the sizes so far>`.
2. Make the arena's `len` the old length plus the table's size.
3. Access the table as `group[(XX_NEW) + (index)]`, with the same bound as before.

Do not make one arena longer than 4194304 words: the bound proofs of ruxc-fast accept an arena up to that length (checked:
4194304 is accepted; 7045120 and 8388608 are refused). A table that does not fit is put in an arena of its own, as `insts`
in irlib is. Only an arena of a different element type needs its own arena (for example the u8 output buffers).

Where this is done now: `ccast/ast.rux` (`ndrec` for the nodes, `strec` for the statements), `irlib/ir.rux` (`irrec`
for the records, `irsmall` for the small tables and the state `gl`, `irfact` for the facts; `insts` is its own arena).
- Only the module's own functions write its arrays. Tasks that need more state add their own module and call these
  functions.
- Not done here: qualifiers (`TQ_*` exist, nothing sets them), struct and union members, function parameters as symbols,
  the lookup of `Var` nodes to symbols, and any check against FTLC's own types.
  functions. A change to `model.rux` goes through the owner of Task 0.
- Not done here: qualifiers (`TQ_*` exist, no parser sets them), struct and union members, function parameters as symbols,
  the lookup of `Var` nodes to symbols, and any check against FTLC's own types. The adapter only reads ccparse's text.

## Layout check: `layout_check.sh`

`layout.rux` lays out the struct and union types as FTLC does (members at the next multiple of their alignment, union
members all at 0, size rounded to the alignment). The check takes the types section that the dump binary (`SYMREF`, default
`/home/nhanjs/projects/ftlc-oc/_run/sym-ref`) prints for each `rux/ccsema/ref/tests/*.c`, removes the size, alignment and
offset numbers, lays the structs out again with `layout_tool`, and compares the result byte for byte with the section.
It also checks that malformed input (a struct that contains itself, a bit-field, an unknown type, a line of no format)
gives status 3 with no output, and that a pointer to the struct itself lays out.

Build: `ruxc --lib=$PWD/rux rux/ccsema/layout_tool.rux OUT`. Run: `sh rux/ccsema/layout_check.sh` (`TMPDIR` a private directory).

Not done: bit-fields, packed structs, `alignas`, and the C++ rules.
  functions.
- Not done here: qualifiers (`TQ_*` exist, nothing sets them), struct and union members, function parameters as symbols,
  the lookup of `Var` nodes to symbols, and any check against FTLC's own types.

## Typing: `typing.rux`, `typing_tool.rux`, `typing_check.sh`

The parser (`rux/ccast`) owns the types and the implicit conversions: every node of its tree carries its type, and a
`Cast` node is where a conversion is needed (FTLC's rules, checked against the typed dump). `ccsema.typing` does not
repeat that work. It reads the tree of `rux/ccast/tu.rux` (`tu < FILE.c | typing_tool`) and prints it in the typed
dump's format with each node's type and its category (a Var is an lvalue, every other expression a prvalue), and the
functions and statements of the body.

Build: `ruxc --lib=$PWD/rux rux/ccsema/typing_tool.rux OUT`. Check: `sh rux/ccsema/typing_check.sh` (`SYMREF`, `RUXC`,
`TMPDIR`). Exit 3 from the program: a construct it does not print (a statement other than Block, Expr, Decl, Return; a
`Decl` without its name, which the parser's tree text does not carry; a node without a type).

Public functions of `ccsema.typing`:
- `run()`: reads stdin into the model (`model::src_read` first) and prints every function.
- `tp_rtype(n) -> t`: the type of node n, as the tree gives it (exit 3 if it has none).
- `tp_child(n, i) -> node`: operand i of n (0 a, 1 b, 2 c), or -1.

Results (`typing_check.sh`, last run): parser inputs (`corpus/task2_integers`, `corpus/task3_operators`, `ref/tests`):
same 45, different 0, unsupported 11 (8 at the parser, 3 for a `Decl` without its name). Shaped inputs
(`typing_tests/*.c`, the same check through the parser): same 10, different 0, unsupported 1 (`t04_assign`, a `Decl`
without its name).

Gap: a bare local declaration (`int x;`) is printed as `Decl` alone in the parser's tree text, which the expected files
of `rux/ccparse-corpus` require. The dump prints `Decl x`, so typing refuses such inputs (exit 3). Printing the name would
change the parser's format for those files; that is a decision for the parser's owner.


## C++ path (`cxx_*.rux`, `lower/lower_cxx.rux`)

The ported C++ front end lives in small modules under `rux/ccsema`: `cxx_state.rux` (namespaces, classes,
functions/overloads, scopes, model symbol/type helpers), `cxx_ast.rux` (parser-local AST), `cxx_type.rux`
(specifiers, declarators, references, parameters), `cxx_expr.rux` (expressions, calls, overload resolution,
printf literal expansion), `cxx_ops.rux` (construction, destruction and member initialization), `cxx_stmt.rux`
(statements, local lifetimes and automatic destructor calls), `cxx_parse.rux` (translation unit, classes,
namespaces, out-of-class members, builtins), `cxx_emit.rux` (builds the model AST/symbols) and
`cxx_static.rux` (the generated `main` wrapper, `main.statics`, `__ftl_global_init` and static globals for global
objects with destructors).  `cxx_over.rux` holds operator names, operator overload selection and the functional-constructor/copy-initialization
helpers; `cxx_virt.rux` holds virtual method flags, class ids and dispatcher records, `cxx_disp.rux` builds the
dispatcher switch bodies, and `cxx_new.rux` builds the synthesized array constructor/destructor helpers and the
dynamic-cast offset helper. The program
`rux/ccsema/lower/lower_cxx.rux` runs this front end and the existing lowering modules; the C program
`rux/ccsema/lower/lower.rux` is unchanged.  `rux/ccast/tok.rux` adds the `::` token and C++ input detection/filtering;
`rux/ccsema/model.rux` adds `ty_ref`.  `cxx_check.sh` compares the C++ corpus with `lower-ref`.
