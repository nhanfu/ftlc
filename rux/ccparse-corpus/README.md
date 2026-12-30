# C parser test corpus

Small C translation units for a Rux port of FTLC's C parser, each with the AST that FTLC 0.4.28's real parser
prints for it. One feature per file: expressions (every precedence level, casts), statements, declarations and
declarators.

## Layout

- `corpus/NAME.c` — `164` complete C files, each with a `main` (FTLC 0.4.28 requires a definition of `main`).
- `expected/NAME.expected` — the reference AST dump of `corpus/NAME.c`, byte for byte.
- `ref/dump.cpp`, `ref/build.sh` — the reference harness: FTLC's own lexer, preprocessor-independent prelude and
  `parse()` from the unchanged `unity.cpp`, printing the function bodies as an indented tree. It is the same
  format as `/home/nhanjs/projects/ftlc/rux/ccparse/ref/dump.cpp`.
- `run.sh PARSER [FILE...]` — compares a parser program with the expected files.
- `check.sh [PARSER]` — checks that the reference still produces every expected file, and runs `run.sh` when a
  parser program is given.

## Output format

For each user function in source order, except FTLC's own `__ftl_*` prelude helpers:

```
func NAME
  <statement tree>
```

The tree indents two spaces per level. Expressions print their `ExprKind` name, `Int VALUE` or `Float %a` for
literals, `NAME` for a variable reference, and ` : TYPEKIND` when a type was resolved. Statements print their
`StmtKind` name. Children follow in the order of `ref/dump.cpp`: `Cast` has one operand, `StmtExpr` has its
statement, `Call`, `InitList`, `Syscall` and `Fma` have their argument list, `Cond` has `a`, `b`, `c`, and
other expressions have `a` then `b`; statements have `expr`, `init`, `body`, then their statement list.
Types are FTLC's `TypeKind` names: `void bool char uchar short ushort int uint long ulong float double ptr
array func struct ref string tparam dep`.

The expected output is FTLC's after its parser's own lowering and constant folding (for example integer constant
expressions become `Int`, local declarations become a nested `Block`/`Decl`, compound literals use a temporary
`Var __tmp`).

## Build and run

The reference needs the read-only FTLC 0.4.28 source tree and g++ (it includes `src/unity.cpp` unchanged):

```sh
sh ref/build.sh /path/to/ftlc-base /path/to/refdump
REF=/path/to/refdump sh check.sh
REF=/path/to/refdump sh check.sh /path/to/parser
sh run.sh /path/to/parser
```

`run.sh` invokes `PARSER` with the C file on stdin (`MODE=stdin`) or as its only argument (`MODE=arg`); the
default `MODE=auto` probes both. A file passes only on exit status 0 and byte-identical stdout. A parser exit
status 3 with empty stdout is counted as unsupported; `run.sh` then exits 3 if that was the only kind of
failure. Scratch files go to `$TMPDIR`.
