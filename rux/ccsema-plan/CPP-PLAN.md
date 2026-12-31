# C++ in the Rux front end: FTLC survey and task plan

Scope of the first C++ work: classes with member functions, `this`, constructors and
destructors with automatic calls, references, function overloading, and namespaces.
Templates (`sema_templates.cpp`), exceptions (`sema_exceptions.cpp`), lambdas, coroutines,
inheritance/virtual functions, and the C++ library are out of scope for now: a construct
that needs them ends the front end with status 3.

Reference: FTLC source, read only, at `/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/src`.
Line numbers below are in that tree.

## 1. How FTLC handles C++

FTLC has no separate C++ semantic pass either. Its parser is one C/C++ parser with a
language switch, and it builds the same typed AST (`front/ast.h`):
- Language mode: `Parser::set_lang` (`front/parser.cpp:1836`) sets `prog_.cxx`; the driver
  passes `cxx` from the input extension, and the preprocessor emits the C++ predefined
  macros (`__cplusplus`, C++ header names) from `rux/pp`'s C++ mode.
- Types: `TypeKind` includes `Ref` (`front/ast.h:11-15`, `ast.h:23`), and `StructDef`
  holds fields, methods, constructors (`sd->ctor`), destructor (`sd->dtor`), bases and
  access information. Methods are ordinary `Func` objects with `cls` set; `make_method`
  (`front/sema_classes.cpp:781`) creates one, with a hidden `this` parameter and the
  `S_this`/`S_dtor` special member names.
- Classes: `class_body` (`front/sema_classes.cpp:1965`) parses members in class scope;
  `enter_class_scope` (`:895`) makes fields and methods visible; `finish_class`
  (`:4410`) completes layout, checks constructors/destructors, and creates implicit
  special members (`implicit_copy_fn` `:5941` and friends). Out-of-class member
  definitions (`C::f`, `C::C`, `C::~C`) go through `out_of_class_body`
  (`front/parse_decls.cpp:6007`, `:6014`) against the class scope.
- `this`: while parsing a member function `this_var_` is a hidden parameter of pointer
  type (`sema_classes.cpp:788`, `this_object` `:1712`); an unqualified member name
  becomes a member of that object (`member_of_this` `:1677`). `member_of`/`field_of`
  turn `.`/`->` into a `Member` expression with the field offset and type
  (`front/parse_exprs.cpp:2209`, `front/sema_exprs.cpp:2940`).
- Constructors and destructors: construction is a call to a constructor `Func` on an
  object address (`construct` `sema_classes.cpp:553`); implicit initialisation and member
  initializer lists are handled by `implicit_init` `:4873`, `init_fields` `:4897` and
  `init_member` `:4937`. Destruction is explicit in the typed AST: `destroy_members`
  `:6759` and `destroy` `:6924` make calls to destructors. Local lifetimes are tracked
  by `LiveObj`/`emit_destroys` (`front/parse_stmts.cpp:1400`) and `pop_scope`
  (`front/parser_state.cpp:741`), so parser-created cleanup calls run at scope exit and
  before returns; static/global objects register their destructors separately
  (`register_static_dtor`, `parse_decls.cpp:6968`).
- References: references are a `Type` kind with `base`, `pcv` and `rref`
  (`ast.h:23-27`). `var_ref`/`ref_var_use` (`front/sema_exprs.cpp:107-112`) make a use
  of a reference an lvalue to the referent; binding takes the address of an lvalue or a
  temporary (`ref_bind_addr` `:442`, `assign_through_refs` `sema_classes.cpp:5413`).
  References affect overload resolution (`sema_exprs.cpp:818`) and code generation
  treats a reference as the address of its referent.
- Function overloading: overloads are a linked list on a name (`next_overload`,
  `sema_overload.cpp:594-597`); declarations with the same parameter types are merged
  (`same_signature`), while different signatures get separate `Func` objects. Calls
  collect the overload set (`call_overload_set` `:15`), build conversion sequences
  (`conv_seq`, `:1300`), and pick the best viable candidate (`pick_overload` `:2209`,
  `pick_ranked` `:2400`). Methods and constructors use the same ranking, with the
  object as an implicit first parameter.
- Namespaces: parser scopes are namespace-aware (`cur_ns_`, `nss_`, `lookup_in`,
  `front/parser_state.cpp:328`, `:493`); namespace names are prefixed into linkage names
  (`ns_prefix`, `front/parser_impl.h:3767-3827`); `using namespace` and namespace aliases
  are handled by the scope lookup (`parser_state.cpp:218-235`). Namespaces can be
  reopened, so their contents merge in one scope.
- Lowering: `ir/lower.cpp` does not need special IR for C++ objects or references: the
  front end has already turned member calls into ordinary calls with an object address,
  references into address/dereference expressions, and constructors/destructors into
  explicit calls. The IR lowers structs, addresses, copies and calls (`Lowerer::lower`,
  `lower.cpp:3680`), with layout from `vector_object_align`/struct layout helpers.

## 2. Approach in Rux

The C path in `rux/pp` -> `rux/ccast` -> `rux/ccsema` -> `rux/irlib` is already
tested against FTLC and must not change. The C++ front end is therefore a separate
Rux module under `rux/ccsema/cpp/` that reads preprocessed C++ and writes C for the
same existing C pipeline:
- all C++ constructs are lowered in the translator: classes become C structs,
  member functions become free functions with a leading `this` pointer, overloads
  get signature-mangled names, namespaces get prefixed names, constructors and
  destructors become explicit call statements, references become pointers with
  automatic address/dereference operations;
- the generated C is ordinary C with no `#include`s, so `ccast`, `meta`, `lower`,
  `ccemit` and the C runtime see exactly what they already support;
- `rux/pp` is run in its existing C++ mode (`predef-cpp.txt`, generated from
  `ftlc -E -dM` of a C++ file) and the translator ignores system-header regions
  from the line markers, while keeping user code; it provides declarations for the
  libc functions the small tests use (`printf`, `putchar`, `puts`, ...). `extern "C"`
  declarations in user code are passed through unmangled;
- anything the translator does not cover exits with status 3 before printing C.
- `rux/ccsema/DRIVER-NEEDS.md` records the driver change needed for `.cpp` inputs:
  preprocess `.cpp` with the C++ predefined macros, run `cpp` to translate to C,
  and feed the result to the existing C stages.

Files to create under `rux/ccsema/cpp/` (each module small enough for the proof
kernel): `cpp_tok.rux` (line-marker filter, lexer, tokens), `cpp_state.rux` (types,
classes, fields, functions, namespaces, locals, output and name mangling),
`cpp_type.rux` (type specifiers and declarators), `cpp_expr.rux` (expression grammar,
name resolution, overload choice, C expression emission), `cpp_decl.rux`
(declarations, class/method scanning), `cpp_stmt.rux` (statements, automatic
destructor calls), `cpp_scan.rux` (pass 1: collect declarations/classes/functions),
`cpp_emit.rux` (pass 2: emit C), and `cpp.rux` (the program). Tests go in
`rux/ccsema/cpp/corpus/` with a run script that compiles each `.cpp` twice: with
`ftlc` (the expected stdout/exit) and through `pp` -> `cpp` -> the Rux C driver
(`ftlc-rux.sh` on the generated `.i`). The check is runtime stdout/exit equality at
`-O0`, with the existing `-O1`/`-O2` / `-c` / `-S` pipeline also exercised by the
driver corpus.

## 3. Ordered tasks

Each task is one commit and keeps every existing check passing.

1. **C++ translation harness and lexer** (`cpp_tok.rux`, `cpp_state.rux` skeleton,
   `cpp.rux`, `cpp/corpus/` + run script).
   - Filter line markers and system headers, lex identifiers, numbers, strings,
     chars, comments and all C/C++ punctuators including `::`, `->`, `~`, `...`.
   - Pass through a C-like C++ subset (`int main`, declarations, expressions,
     statements) with names unchanged; support `extern "C"` prototypes and
     `#include <stdio.h>`-style system headers via built-in libc prototypes.
   - Test: corpus cases with `printf`, `if`, loops, functions, structs (no C++
     features yet); compare exit status and stdout with FTLC. Unsupported syntax
     exits 3 with no output.

2. **Namespaces** (`cpp_state.rux`, `cpp_scan.rux`, `cpp_expr.rux`, `cpp_type.rux`,
   `cpp_emit.rux`).
   - `namespace N { ... }`, nested and reopened namespaces, qualified names
     `N::x`, `N::C`, `N::f(...)`, leading `::`, and `using namespace N;` lookup.
   - Mangle namespace-scope names deterministically so namespaces with the same
     member name do not collide in C.
   - Test: global variables, functions, structs and nested namespaces; qualified
     and unqualified uses; compare with FTLC.

3. **Classes with fields and member functions; `this`** (`cpp_state.rux`,
   `cpp_type.rux`, `cpp_decl.rux`, `cpp_expr.rux`, `cpp_emit.rux`).
   - `struct`/`class Name { fields; methods }`, access specifiers skipped, member
     declarations and inline definitions, out-of-class `Ret C::method(...)`.
   - Fields as C struct members; methods as free functions with a leading `C *this`;
     `obj.m(...)`, `ptr->m(...)`, `this->field`, `(*this).field`, implicit member
     field/method lookup, `obj.field` / `ptr->field` assignment and reads.
   - `const` member qualifiers accepted and ignored; no inheritance/virtual.
   - Test: member reads/writes, chained calls, pointer/reference to object through
     `->`, implicit member access inside methods, out-of-class definitions.

4. **Constructors and member initializer lists** (`cpp_decl.rux`, `cpp_stmt.rux`,
   `cpp_expr.rux`, `cpp_emit.rux`).
   - Constructors declared/defined inside and outside the class, overload placeholders
     resolved by task 6; local declarations `C c;`, `C c(args);`, `C c = ...` for
     scalar copy if valid; initializer list `C(...) : member(arg), ...` for scalar and
     class-typed members; implicit default construction of class-typed members.
   - Constructor calls emitted at the declaration point, before the rest of the
     block statement.
   - Test: ctor prints and member values; constructor with arguments; member
     initializer list; nested class-typed members.

5. **Destructors and automatic calls** (`cpp_stmt.rux`, `cpp_emit.rux`,
   `cpp_decl.rux`).
   - `~C()` declarations/definitions; implicit destructor for classes with class-typed
     members that need destruction; member destructors run in reverse declaration
     order after the user body.
   - Automatic destructor call for each local class object at block exit, nested
     block exit, `return`, `break`/`continue` out of scopes, in reverse construction
     order; destruction is skipped when a branch does not reach the object's scope.
   - Test: print in ctor/dtor across nested scopes, loops with break/continue,
     early return, and member objects.

6. **References** (`cpp_type.rux`, `cpp_expr.rux`, `cpp_stmt.rux`, `cpp_decl.rux`).
   - `T&` locals, parameters, return types, and class fields (stored as `T*`);
     initialisation by address of an lvalue; automatic dereference on reads/writes and
     member access; address binding at call and return; `const T&` accepted and
     treated as an ordinary reference; rvalue references `T&&` and binding to
     temporaries refused with status 3.
   - Test: reference locals aliasing globals/locals, swap/reference parameters,
     reference members in constructors, reference returns used as lvalues, const
     references.

7. **Function overloading** (`cpp_state.rux`, `cpp_expr.rux`, `cpp_scan.rux`,
   `cpp_emit.rux`).
   - Overload sets for free functions, methods, and constructors; declarations and
     definitions with matching parameter types share one mangled C name; distinct
     signatures get distinct names.
   - Simple ranking: exact match, reference binding, derived/pointer/integer/float
     conversions; arity must match (or variadic); ambiguous or no viable candidate
     exits 3. Default arguments and templates are refused for now.
   - Test: `f(int)`, `f(double)`, `f(int,int)`, methods with overloads, overloaded
     constructors; call results compared with FTLC.

8. **Integration and unsupported constructs** (`DRIVER-NEEDS.md`, `cpp/README.md`,
   corpus check script, final cleanup).
   - Document the exact `.cpp` transformation for `rux/ccdriver/ftlc-rux.sh` and add
     `cpp` to the checked programs; keep C driver behavior unchanged.
   - Reject `template`, `try`/`catch`/`throw`, inheritance, virtual functions,
     lambdas, `new`/`delete`, `operator` overloads and other unhandled tokens with
     status 3 before any output.
   - Run the full required check list and commit.

## 4. Test corpus shape

`rux/ccsema/cpp/corpus/` holds small `.cpp` files named by feature:
- `t01_printf.cpp`, `t02_locals.cpp`, ... (harness),
- `ns01_*.cpp`, ... (namespaces),
- `cls01_*.cpp`, ... (classes and `this`),
- `ctor01_*.cpp`, ... (constructors),
- `dtor01_*.cpp`, ... (destructors),
- `ref01_*.cpp`, ... (references),
- `ov01_*.cpp`, ... (overloading).

Each file prints only with `printf` and returns a deterministic status. The check
compiles it with `FTLC_NOCACHE=1 stage2` and with the Rux path and compares both
stdout and exit status. Files whose C++ constructs are out of scope are run through
the translator alone and must exit 3 with empty stdout.
