# C++ front end in Rux

`rux/ccsema/cpp/cpp.rux` reads preprocessed C++ and writes C for the existing compiler pipeline.
It covers the first C++ subset: classes with fields and member functions, `this`, constructors and
destructors (with member initializer lists and automatic local destructor calls), references,
function overloading, and namespaces.  Templates, exceptions, inheritance, virtual functions,
lambdas, `new`/`delete`, `typedef`/`using` aliases and the C++ library are not covered and exit 3.

The plan and FTLC survey are in `rux/ccsema-plan/CPP-PLAN.md`.  Driver changes for direct `.cpp`
inputs are listed in `rux/ccsema/DRIVER-NEEDS.md`.

## Modules

| file | module | role |
|---|---|---|
| `cpp_tok.rux` | `ccsema.cpp_tok` | stdin filter (line markers, system headers), lexer, tokens and keywords |
| `cpp_state.rux` | `ccsema.cpp_state` | types, classes, fields, functions, globals, namespaces, locals, generated names, C output |
| `cpp_type.rux` | `ccsema.cpp_type` | declaration specifiers, declarators, parameters, type names |
| `cpp_expr.rux` | `ccsema.cpp_expr` | expression AST and grammar, name resolution, overload choice |
| `cpp_emit_expr.rux` | `ccsema.cpp_emit_expr` | C emission of expressions and calls |
| `cpp_scan.rux` | `ccsema.cpp_scan` | pass 1: namespaces, classes, methods, functions, globals, implicit special members |
| `cpp_decl.rux` | `ccsema.cpp_decl` | local declarations, constructor member initialization, destructor field calls |
| `cpp_dtor.rux` | `ccsema.cpp_dtor` | stack of local objects with automatic destructors |
| `cpp_stmt.rux` | `ccsema.cpp_stmt` | statements, scopes, loops, returns with destructor calls |
| `cpp_emit.rux` | `ccsema.cpp_emit` | pass 2: C structs, prototypes, globals and function bodies |
| `cpp/cpp.rux` | program | read, lex, scan, finalize, emit |

## Building and checking

```sh
export RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast
export TMPDIR=/path/to/private/scratch
/home/nhanjs/projects/rul-wt/ruxc-fast/rux/build/ruxc --lib=$PWD/rux rux/ccsema/cpp/cpp.rux /tmp/cpp
sh rux/ccsema/cpp/check.sh
```

The check builds `pp` and `cpp`, preprocesses every `corpus/*.cpp` with
`rux/ccast/inc/predef-cpp.txt`, translates to C, compiles with `rux/ccdriver/ftlc-rux.sh`, and
compares stdout and exit status with FTLC.  `corpus/unsupported/*.cpp` must exit 3 with no output.
The last run passed 9 corpus programs and rejected 7 unsupported inputs.
