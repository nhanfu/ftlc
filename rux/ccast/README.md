# rux/ccast: the C parser as modules

The C parsers of FTLC's front end (src/front/parse_*.cpp) were three stand-alone programs in `rux/ccparse/`: expression,
statement and declaration, each with its own token reader, AST storage and printer. This folder is the one copy of that
code. The three programs and the whole-translation-unit program are now thin files over the modules.

## Build

```
RUXC=/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-ccast \
  $RUXC --lib=$PWD/rux rux/ccast/tu.rux OUT          # the whole translation unit (tu < FILE > TREE)
```

Run from the worktree root. `--lib=<worktree>/rux` is the folder that holds `ccast/`, so `use ccast.tok` finds
`rux/ccast/tok.rux`. Without it the build fails. Other programs: `rux/ccparse/expr/expr.rux`, `rux/ccparse/stmt/stmt.rux`,
`rux/ccparse/decl/decl.rux` (same build line). `sh rux/ccast/check.sh` builds all four and runs the checks.

## Layers

```
tok   the input, the keywords and kind names (one data group, names), the lexer, the state word, the token arrays
 |
cty   the integer types (codes TY_*), the promotions, the usual arithmetic conversions, the wrap of a value to a type
 |
ast   the node and statement storage (with each node's type), the output buffer, the dump printer, start(mode)
 |
sym   the symbol table (ys, yn, yk, yp, yt; yq holds the parameter types); sym_reset, sym_push, sym_find
 |
expr  the expression grammar (parse_expr and below), the conversions and the folding; run() is the expression program
 |
decl  the declarations inside a block: specifiers, declarators, parameters, local declarations
 |
stmt  the statement grammar (parse_stmt, parse_items, switch, goto); run() is the statement program
 |
unit  the external declarations and function definitions; run() is the translation unit program
```

A module imports the ones above it with `use ccast.NAME`. Calls across modules are written `NAME::function(...)` and
constants `NAME::K_ID`. Inside a module the names are plain.

## Module functions

| module | public functions and constants |
|---|---|
| `tok` | `fail(code)` (exit with status code, no output); `read_input()`, `lex()`; `peek_kind()`, `advance()`, `at_kw(w)`, `expect(k)`; `is_keyword`, `kw_init`, `kn_init`, `kn_char(x)` (kind-name byte); `mode_has(bit)`; accessors `tk_get/tk_set`, `tv_get/tv_set`, `tl_get/tl_set`, `src_get`, `st_get/st_set`, `kat_get/kat_set`, `klen_get/klen_set`; constants `K_*` (token kinds), `KW_*` (keyword indices), `S_*` (state words; `S_MODE` is 11), `MODE_SYM` 1, `MODE_DECL` 2, `MODE_ELSE` 4 |
| `ast` | `start(mode)` (every program calls it first); `new_node(k, v, n, a)`, `new_bin(k, a, b)`, `kind_of(m)`; `new_stmt(k)`; `print_tree(m, d)`, `print_stmt(m, d)`, `flush()`; accessors `nk_get/nk_set` ... `nx_get/nx_set` (node fields) and `sk_get/sk_set` ... `snx_get/snx_set` (statement fields); constants `N_*` (expression node kinds), `S_BLOCK` ... `S_DECL` (statement kinds) |
| `sym` | `sym_reset(mark)`, `sym_push(s, n, k, p)`, `sym_find(s, n)` (-1 when none); accessors `ys_*`, `yn_*`, `yk_*`, `yp_*`; constants `SY_INT`, `SY_OBJ`, `SY_IFUNC`, `SY_OFUNC`, `MAXSYM` |
| `expr` | `parse_expr()` (the grammar; the other `parse_*` levels, `prec_of`, `binop_node`, `compound_node`); `run()` |
| `decl` | `parse_specs(local)`, `parse_params()`, `parse_declarator(spec, param)`, `parse_local_decl()`, `is_decl_start()`, `at_qualifier()`, `at_void_params()`; constants `DK_*` |
| `stmt` | `parse_stmt()`, `parse_items(m, closer)`; `run()` |
| `unit` | `parse_external()`, `define_function(sym)`; `run()` |

Every node, statement, token and symbol is a record in an arena, or in a region of one (ccsema/README.md, "Regions").
The accessors mask the index to the table size, so each access is in bounds; the parsers never index an arena directly.

## The dialect of a run

`tok` keeps a mode word (`S_MODE`). The three programs differ only in it:

| program | `start(mode)` | names | calls | declarations | else / step printed |
|---|---|---|---|---|---|
| expr | 0 | int variables | any name | no | no |
| stmt | `MODE_ELSE` | int variables | any name | no | yes (Else, Step lines) |
| tu / decl | `MODE_SYM + MODE_DECL` | declared symbols | declared int functions | yes | no |

The lexer is the superset (hexadecimal, octal and character constants, braces, semicolons). See "Behaviour changes".

## Names and data

- Keywords and kind names are one data group, `names` in `tok.rux`: `KW` at offset 0, `KN` at `KN_OFF`. Read a keyword
  with `names["KW.off" + i]`, a kind name with `kn_char(x)`.
- Add a kind name (a new node or statement kind): append its name to the end of `KN` in `tok.rux`, and add the constant
  in `ast.rux`. Adding a keyword changes `KN_OFF`: update the literal in `tok.rux` too.
- Do not add a second data group to a module. The compiler reads a second group's bytes from the first group's place
  (found while building this: `kn[0]` gave `kw`'s first byte). Put any further name table in `names`.

## Checks

- `sh rux/ccast/check.sh` (needs `TMPDIR`): builds the four programs, runs `ccparse/expr/check.sh`, the corpus with
  the tu program (`ccparse-corpus/run.sh`) and `ccparse/decl/check.sh`. Exit 3 from the corpus is the unsupported files.
- `ccparse-report/run_report.sh EXPR STMT` measures the expression and statement programs on the corpus.
- `REF=<refdump> sh rux/ccparse-corpus/check.sh [PROGRAM]` checks the reference and then the program.

Results when the modules were made (old programs, then the module programs):

| check | before | after |
|---|---|---|
| `ccparse/expr/check.sh` | 63 same, 0 different, exit 0 | 63 same, 0 different, exit 0 |
| `ccparse/decl/check.sh` (corpus, decl program) | 75 same, 0 different, 89 unsupported, exit 3 | 75 same, 0 different, 89 unsupported, exit 3 |
| `ccparse-corpus/check.sh` reference (`REF`) | 164 same, 0 different | 164 same, 0 different (the reference is unchanged) |
| corpus whole files, expr and stmt programs | 0 same, 164 unsupported | 0 same, 164 unsupported |
| `ccparse-report/run_report.sh` | 60 same, 8 same after dropping Else/Step, 16 differs, 16 blocked, 64 unsupported | 63 same, 8 same after dropping Else/Step, 15 differs, 16 blocked, 62 unsupported |

The report changes are three corpus files, all to correct output: e02 (hex) and e04 (char) were unsupported and are
now same; e03 (`052`) printed a wrong value before and is now same.

Beyond check.sh, the old and new programs were compared byte for byte, stdout and exit status, on every input in the
repository and on 4,500 random inputs (1,500 expressions, 1,500 statement lists, 1,500 units): 0 differences. The random
inputs have no hexadecimal, octal or character literals; those are the only inputs that change, see below.

## Types and conversions (added after the first version)

Every node has a type, printed as `: NAME` (int, uint, char, uchar, short, ushort, long, ulong; `long long` prints as
long). The rules are FTLC's, read from its output (`rux/ccparse/ref/dump.cpp` on probe files):

- An integer literal has the type its suffix and value give (`u`, `l`, `ul`; a decimal without suffix is int, then
  long). `'a'` is int.
- The integer promotions give a Cast to int around a char, short or unsigned short operand. The usual arithmetic
  conversions convert both operands of + - * / % & | ^ and of the comparisons to the common type; a shift converts
  only its left operand; `&&` and `||` do not convert.
- A value that changes type is wrapped in a Cast, except a constant, which is retyped and wrapped to the new type
  (`char c = 300` is `Int 44 : char`). A cast to the type the operand already has is dropped.
- Two constants are folded into one (`1 + 2`, `1 < 2`, `sizeof(int)`), except `&&` and `||`. A division is folded only
  by a positive constant (the prover of ruxc needs that; a negative divisor is left unfolded, not covered).
- Assignment, a local initializer, a call argument, a return and the second and third operands of `?:` are converted
  to the type they need. A compound assignment is `x = (x op v)` converted to x's type.
- `!x` is `Eq(x, 0)` with no conversion. `sizeof` is an unsigned long constant. A switch operand is promoted.
- `long long` has its own type code (TY_LLONG) because FTLC keeps a separate type object for it: a conversion between
  it and long is a Cast.
- The expression program converts its expression to int first, as the reference's `return EXPR;` does
  (`rux/ccparse/ref/gen.sh`).

Switch, case, default, goto and labels are parsed (see stmt.rux for the shape the dump gives them).

## Behaviour changes

- Octal: `010` is 8 (the old expression and statement programs printed 10).
- Hexadecimal `0x10` and character constants `'a'` are read (the old expression and statement programs ended with
  status 3). The declaration program already read them.
- Everything else prints exactly as before.

## Results after the type and switch work

| check | before | after |
|---|---|---|
| `ccast/check.sh` expr check | 63 same, 0 different | 63 same, 0 different |
| `ccast/check.sh` corpus with tu (`ccparse-corpus`) | 75 same, 0 different, 89 unsupported | 85 same, 0 different, 79 unsupported |
| statement program, old and new on the 164 corpus files | - | identical on all 164 |
| `rux/ccsema/corpus` (86 inputs, reference dump) with tu | 50 same, 36 unsupported | 86 same, 0 different, 0 unsupported |

The tree that `rux/ccsema/adapter.rux` reads is the same format; the round trip (`tree` on the output of the declaration
program) is byte for byte on all 171 trees the declaration program produces. The `rux/ccsema/check.sh` build line has
no `--lib` for `ccast`, so that script fails at its first build, on the unchanged branch as well.

The expression program's test list moved four tests from `tests/unsupported/` to `tests/` (big literals, `(long)`,
`sizeof`), with expectations from the reference.

## Next tasks

Each task is one feature. The `files` column is what it edits; two tasks that share a file must not run at once. The
corpus files are in `rux/ccparse-corpus/corpus`; a task is done when its files pass `ccparse-corpus/run.sh` on the tu
build and `rux/ccast/check.sh` still passes.

| # | feature | files | corpus | shares with |
|---|---|---|---|---|
| 1 | `switch`, `case`, `default` | done | s16, s17, s18, s39 | 2 |
| 2 | `goto` and labels | done | s21, s22 | 1 |
| 3 | `return` without a value | `stmt.rux` | s04 | none |
| 4 | string literals | `tok.rux` (lexer), `expr.rux` (primary), `ast.rux` (print) | e05 | 5, 1, 2 |
| 5 | floating literals (`Float %a`) | `tok.rux` (lexer), `expr.rux`, `ast.rux` | e06 | 4 |
| 6 | subscript and member access | `expr.rux`, `ast.rux`, `sym.rux` (member names) | e09, e10, e11 | 7, 8 |
| 7 | address-of and dereference | `expr.rux` (unary), `ast.rux` | e48, e49 | 6, 8 |
| 8 | casts to pointer types, `sizeof` of pointers | `expr.rux` (type words, unary); integer casts and `sizeof` of integers are done | e51, e56 | 6, 7, 9 |
| 9 | `typedef` names | `sym.rux` (kind SY_TYPEDEF), `decl.rux` (is_decl_start, parse_specs) | d30–d34, d52 | 8, 10 |
| 10 | `struct`, `union`, `enum` tags | new `tag.rux` (module `ccast.tag`), `decl.rux` (one call in parse_specs) | d35–d43, s29–s31 | 9 |
| 11 | function prototypes, `(void)` and varargs parameters | `unit.rux` (parse_external), `decl.rux` (parse_params) | d16, d18, d19 | 12 |
| 12 | several declarators in one declaration | `decl.rux` (parse_local_decl), `unit.rux` (parse_external) | d50, s25 | 11 |

Rules for a task: a new node kind goes in `ast.rux` (constant and printing) and its name at the end of `KN` in `tok.rux`;
a new token goes in `tok.rux` (`K_*` constant, lexer); a new symbol kind goes in `sym.rux`. Keep the programs' output
unchanged for the old inputs: run `rux/ccast/check.sh` before and after.
