# ccsema: the shared module of the C semantic analysis (Task 0)

The state that every later C semantic stage uses: the typed AST, the types, the symbols and scopes, the annotations on
expression nodes, and the dump that prints them. Written under `rux/ccsema/` only. It is the module described in
`rux/ccsema-plan/PLAN.md`, section 4. Only this task edits `model.rux`; a change to it goes through the owner of Task 0.

Files:
- `model.rux`: the module `ccsema.model` (storage, types, symbols, scopes, nodes, the dump). Calls are `model::NAME`.
- `adapter.rux`: the module `ccsema.adapter`. Reads ccparse's tree text into the model (`adapter::read_tree`). This is
  the only file that knows ccparse's format; when `rux/ccast` replaces `rux/ccparse`, only this file changes.
- `tree.rux`: the program. Reads the tree on stdin, annotates integer literals, prints the tree, types, symbols and
  annotations.
- `selftest.rux`: the program that drives the constructors, scopes and symbol table, which `tree.rux` does not use.
- `check.sh`: the test (below).

## Build and run

Run from the worktree root. `--lib` is the folder that holds `ccsema/`, so `use ccsema.model` finds `ccsema/model.rux`.

```
export TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-semamodel   # a private directory
RUXC=/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc
$RUXC --lib=$PWD/rux rux/ccsema/tree.rux OUT
decl < FILE.c | OUT            # decl is rux/ccparse/decl/decl.rux built on its own
sh rux/ccsema/check.sh
```

Exit status of `tree`: 0 printed; 3 the input is not ccparse's tree (nothing printed); 4 a table is full; 1 a read or
write error.

## Output of `tree`

1. The tree, one node per line in creation order (preorder), in exactly ccparse's format:
   `KIND[ VALUE|NAME][ : TYPE]`, two spaces per depth. A function is `func NAME` at depth 0. For the same input the
   tree part is byte for byte the input.
2. `; types`: one line per type record: `type T KIND size S align A signed G [base B] [count N] [params P...]`.
3. `; symbols`: one line per symbol: `sym S NAME KIND scope D global G ty T`.
4. `; annotations`: one line per node with a category, a constant or a symbol: `ann N cat C [const V] [sym S]`.
   `N` is the node's position in the tree (creation order). `V` is the constant value (the name is `const` but the
   number printed is `CVAL`).

## Public functions of `ccsema.model`

Source and words
- `src_read() -> i64`: reads all of stdin into the source (program needs `cap STDIO`). Exit 4 when it does not fit.
- `src_at(i) -> i64`: byte `i` of the source, 0 outside.
- `gl_get(g)`, `gl_set(g, v)`: module words `G_*` (`G_SRCN`, `G_NND`, `G_NTY`, `G_NTPAR`, `G_NSY`, `G_NSCP`, `G_NSCM`).
- `reset() -> i64`: clears the module, and makes the basic types (records 0..11). Call it first.
- `kind_by_name(off, n) -> i64`: the `NK_*` kind of the word `src[off..off+n)`, or -1.

Lists in the data group (names are printed from these)
- `list_find`, `list_start`, `list_end`: items of a `|` separated list in the data group.
- `src_same(a, na, b, nb)`, `src_same_data(doff, soff, n)`: byte comparisons.

Nodes (the AST; creation order is preorder when the adapter builds them)
- `nd_add(parent, kind, toff, tlen) -> n`: appends a node as the last child of `parent` (-1 for a root). The name is
  `src[toff..toff+tlen)` (`tlen` 0 for none). -1 when full. Set the rest with the functions below.
- `nd_count()`, `nd_kind(n)`, `nd_parent(n)`, `nd_first(n)`, `nd_next(n)`, `nd_depth(n)`: the structure. `first` and `next`
  give the children in order (-1 at the end).
- `nd_txt_off(n)`, `nd_txt_len(n)`: the name (length 0 for none).
- `nd_has_val(n)`, `nd_val(n)`, `nd_set_val(n, v)`: the value of a number (`Int`).
- `nd_ty(n)`, `nd_set_ty(n, t)`: the type record of the node (-1 for none).
- Annotations: `nd_cat(n)`, `nd_set_cat(n, c)` (`CAT_NONE`, `CAT_RVALUE`, `CAT_LVALUE`); `nd_is_const(n)`,
  `nd_cval(n)`, `nd_set_const(n, v)` (the constant flag and value); `nd_sym(n)`, `nd_set_sym(n, s)`.

Types (records 0..11 are the basic types; a type is a record index)
- `ty_count()`, `ty_kind(t)`, `ty_size(t)`, `ty_align(t)`, `ty_signed(t)`, `ty_base(t)`, `ty_count_of(t)`,
  `ty_nparams(t)`, `ty_param(t, k)`: the fields. A kind is a `TK_*` value (the FTLC TypeKind order).
- `ty_ptr(base)`, `ty_array(base, count)`: interned (the same record for the same kind, base and count; count -1 is an
  array of unknown size).
- `ty_func_new(ret)` then `ty_func_param(t, p)` for each parameter, before any other function type is made.
- `ty_named(off, n) -> t`: the type for a word of ccparse's dump (`int`, `ptr`, `struct` ...), -1 when unknown. A word
  that is not basic gives a record of that kind with unknown details.
- `ty_intern`, `ty_add`, `ty_layout`: used by the above. Sizes are for LP64 and are not yet compared with FTLC; that is
  Task 2's check. Struct layout is left for Task 7 (it stays 0 / 1).

Symbols and scopes
- `sym_declare(off, n, kind, ty) -> s`: declares a name in the current scope; -1 when the name is already declared
  there. Kinds: `SYK_VAR`, `SYK_PARAM`, `SYK_FUNC`.
- `sym_lookup(off, n) -> s`: the innermost visible symbol with that name, or -1.
- `scope_push() -> i64`, `scope_pop() -> i64`, `scope_depth()`: nested scopes; a popped scope's symbols stop being
  visible but stay in the table (the dump prints them).
- `sy_count()`, `sy_get(s, f)`, `sy_set(s, f, v)`, `sy_add(...)`: the symbol records (`SY_*` fields).

Output
- `out_byte(c)`, `out_src(off, n)`, `out_data(off, n)`, `out_num(v)`, `out_item(loff, llen, idx)`, `out_flush()`: the
  buffer and its writes (`out_flush` writes stdout).
- `dump_tree()`, `dump_types()`, `dump_syms()`, `dump_anns()`, `dump_all()`: the sections above.

## Public functions of `ccsema.adapter`

- `read_tree() -> i64`: `reset()`, then reads stdin and builds the nodes, the function symbols and their scopes. 0 on
  success, 3 when the input is not in the format. Format: `func NAME`, then the body two spaces deeper per level; each
  other line `KIND`, `KIND WORD`, `KIND : TYPE` or `KIND WORD : TYPE`, where WORD is a decimal number of at most 18
  digits or a name.

## Test: `check.sh`

- Builds `rux/ccparse/decl/decl.rux` and `tree.rux`. For every `rux/ccparse-corpus/corpus/*.c` that the decl parser accepts:
  the decl output must equal `expected/NAME.expected`; `tree` must accept it; the first lines of its output must be the
  input byte for byte (round trip); and reading that tree again must give the same output (same bytes for the same input).
- Malformed trees must give status 3 and print nothing.
- A derived-type tree checks that `ptr` is one record and `array`, `struct`, `func` get their own.
- `selftest` must print the values worked out by hand.

Last run: 75 corpus files round-tripped, 89 corpus files the decl parser rejects (status 3, skipped), 6 malformed trees
rejected, the derived-type and self-test checks passed, 0 failed.

## Limits and rules

- Rux limits: at most 4 parameters per function and 48 record fields; `&&` and `||` evaluate both sides. Records are 16
  words wide; every index is masked to its arena.
- Only the module's own functions write its arrays. Tasks that need more state add their own module and call these
  functions. A change to `model.rux` goes through the owner of Task 0.
- Not done here: qualifiers (`TQ_*` exist, no parser sets them), struct and union members, function parameters as symbols,
  the lookup of `Var` nodes to symbols, and any check against FTLC's own types. The adapter only reads ccparse's text.
