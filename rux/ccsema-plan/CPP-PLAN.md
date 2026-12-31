# C++ in the Rux front end: FTLC approach and port plan

Scope: classes with fields and member functions, `this`, constructors and destructors with
automatic calls, references, function overloading, and namespaces.  Templates, exceptions,
lambdas, coroutines, inheritance/virtual functions, `new`/`delete`, operator overloading
and the C++ library are refused with status 3.

Reference: FTLC source, read only, at `/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/src`.

## 1. How FTLC handles C++

FTLC has one C/C++ front end.  C++ is parsed and resolved into the same typed AST as C;
there is no C++-to-C text translation.  Lowering then sees ordinary functions, calls,
addresses, struct members, loads and stores.

- **Lexer and input** (`front/lexer.cpp`, `front/parser.h`): C++ tokens (`::`, `~`, class
  and namespace words) and a language switch (`Parser::set_lang`, `parser.cpp:1836`).
  The preprocessor emits the C++ predefined macros (`__cplusplus`).
- **Types** (`front/ast.h`, `front/types.cpp`): `TypeKind::Ref` is a first-class type with
  `base`, `pcv` and `rref`; struct/class `StructDef` holds fields, methods, constructors
  (`sd->ctor`), destructor (`sd->dtor`) and bases.
- **Scopes and namespaces** (`front/parser_state.cpp`, `front/parser_impl.h`): scopes hold
  namespace entries; namespaces are reopened and merged, `using namespace` is looked up
  through the chain (`lookup_in`), and namespace names prefix linkage names (`ns_prefix`).
- **Members and `this`** (`front/sema_classes.cpp`): `class_body` parses members in class
  scope; `enter_class_scope` makes fields and methods visible.  A method is an ordinary
  `Func` with `cls` set, a hidden leading `this` parameter of pointer-to-class type
  (`make_method`, `sema_classes.cpp:781`) and the qualified name `C::m`.  Unqualified
  member names resolve through `member_of_this` (`:1677`); `.`/`->` make a `Member`
  expression with the field offset and type (`parse_exprs.cpp:2209`,
  `sema_exprs.cpp:2940`).  Reference fields and variables are dereferenced on use
  (`ref_var_use`, `parser_impl.h:4043`; `field_of`).
- **Constructors and destructors** (`front/sema_classes.cpp`, `front/parse_stmts.cpp`):
  construction is a call to a `Func` named `C::C` on the object address; destructor is
  `C::~C`.  `implicit_init`/`init_fields`/`init_member` (`:4873`, `:4897`, `:4937`)
  build member initializer lists and implicit member construction; `destroy_members`/
  `destroy` (`:6759`, `:6924`) build destructor calls.  Parser-side `LiveObj` and
  `emit_destroys` (`parse_stmts.cpp:1400`, `parser_state.cpp:741`) insert destructor
  calls at scope exits, before returns and before break/continue jumps; implicit
  destructors are synthesized for classes with fields needing destruction.  Static
  objects register destructors (`register_static_dtor`, `parse_decls.cpp:6968`) and
  `wrap_main_for_statics` (`sema_classes.cpp:8879`) creates `main.user`, `main.statics`
  and the `__ftl_static_seq` / guards.
- **References** (`front/ast.h`, `front/sema_exprs.cpp`, `front/parse_exprs.cpp`):
  a reference is a `TypeKind::Ref`; a reference variable stores an address.  A use of a
  reference variable is an lvalue to its referent (`ref_var_use`), and binding takes the
  address of an lvalue (`ref_bind_addr`, `sema_exprs.cpp:442`); reference parameters and
  return values are passed as addresses.  In IR a reference is an 8-byte pointer value
  (`value_ty(Ref)=I64`, `mem_ty(Ref)=ptr`, `tbaa_of(Ref)=Pointer`), initialized with a
  store without a tbaa tag (`lower.cpp:3004`).
- **Overloading** (`front/sema_overload.cpp`): overloads are a linked list on a name
  (`next_overload`); redeclarations with `same_signature` merge.  Calls collect the
  candidate set and pick the best conversion sequence (`conv_seq`, `pick_overload`,
  `pick_ranked`).  Overloaded functions keep the same source/linkage name; IR
  distinguishes them by their signature.
- **Lowering** (`ir/lower.cpp`): no special C++ nodes.  Member calls are ordinary calls
  with the object address first; members are `Member` with an offset; references are
  pointer loads/stores; constructor/destructor/member-initializer calls are explicit
  calls in the AST built by the front end.  Constructors return void and use the hidden
  `this` pointer as their first argument.  IR function names are the qualified C++ names
  (`C::m`, `C::C`, `C::~C`, `N::f`).

## 2. Rux port structure

The C path (`rux/pp` -> `rux/ccast` -> `rux/ccsema` -> `rux/irlib`) stays the C parser
and must produce the same IR as before.  C++ is added as a front-end path in the same
modules:

- `rux/ccast/tok.rux`: `::` token, C++ mode and system-header filtering for preprocessed
  C++ input, keeping C input byte-for-byte unchanged.
- `rux/ccast/cty.rux`: `Ref` type in the C type layer.
- `rux/ccsema/model.rux`: `TK_REF` type constructor/intern and ownership of class members
  (struct fields already exist); function symbols may share an overloaded source name.
- `rux/ccsema/cxx_*.rux` (small modules): lexer-facing C++ parser state (namespaces,
  classes, methods, overloads, scopes), types/declarators, expression parsing and
  overload choice, statements and local object lifetimes, top-level parser, and the
  emitter that builds the same typed model AST and function symbols that the C path
  uses (no C text is written).
- `rux/ccsema/lower_*.rux`: reference type support (pointer value/mem/sign/tbaa),
  reference stores without tbaa, overload-aware root lookup using model node symbols,
  and the existing member/struct/call code.

The C++ front end reads preprocessed C++ (line markers filtered, system header regions
skipped as in the first round, user code kept), resolves it to the typed model, and the
existing lowering prints IR comparable with `lower-ref`.  `rux/ccsema/DRIVER-NEEDS.md`
records what `rux/ccdriver` needs to pass `.cpp` inputs to this path.

## 3. Ordered tasks (one commit each)

Keep every existing check passing and C IR unchanged after each task.

1. **Plan rewrite and C++ lexer/input mode** (`rux/ccast/tok.rux`,
   `rux/ccsema/model.rux` skeleton).
   - Add `K_DCOLON` (`::`) and a C++ input filter/mode that drops `#` markers and system
     header regions, detects `.cpp` input or C++ only syntax, and leaves C input
     untouched.
   - Add `ty_ref` to `model` (and `cty` `DT_REF`/name), plus the extra model helper for
     an overloaded function symbol and call-node `ND_SYM`.
   - Test: existing C checks unchanged; a C++ file with `::` is detected and reaches
     the C++ entry point.

2. **C++ state, namespaces and scopes** (`rux/ccsema/cxx_state.rux`,
   `cxx_ast.rux`).
   - Own namespace table (reopen/nest), `using namespace` list, scope stack, class
     metadata keyed by model struct type, function/overload records, parameter records,
     local symbols and model symbol/type creation helpers.
   - Names are stored in the model text area; qualified linkage names `A::B::f` are
     generated; qualified and unqualified lookup honors namespace chain and using lists.
   - Test: namespace parse/emission program with nested/reopened namespaces and
     `using namespace`, compared with `lower-ref`.

3. **Types, declarators, references** (`rux/ccsema/cxx_type.rux`,
   `rux/ccsema/model.rux`, `lower_types.rux`).
   - Parse declaration specifiers (`int`, `char`, `short`, `long`, `unsigned`, `signed`,
     `float`, `double`, `void`, `bool`, `const`, `static`, `extern`, class/struct names,
     `class`/`struct` tags, `auto` refused), declarators: pointers, references `T&`
     (lvalues only; `T&&` refused), arrays (basic), function parameter lists, abstract
     type names for casts/sizeof.
   - References are `TK_REF` model types; lower treats them as pointer-sized i64 with
     signed flag and pointer tbaa on loads, no tbaa on reference stores; reference
     variables/fields/params/returns store/load addresses; uses are dereferenced lvalues.
   - Test: reference locals/parameters/returns/members swapped/aliased, compared with
     `lower-ref`.

4. **Classes, fields, member functions and `this`** (`cxx_type.rux`, `cxx_expr.rux`,
   `cxx_decl.rux`, `cxx_parse.rux`).
   - Parse `struct`/`class Name { ... }`, fields and member declarations/inline
     definitions, out-of-class `Ret C::m(...)`; methods get qualified name `C::m`, a
     hidden leading `this` parameter of pointer-to-class type, and member bodies see
     fields/methods through `this`.
   - `.`/`->` produce model `Member` nodes with field index/type; `this->x`, `(*this).x`,
     implicit field/method access; method calls become ordinary calls with the object
     address as argument.  `const` member qualifiers and access specifiers accepted and
     ignored; inheritance/virtual refused with status 3.
   - Test: member reads/writes, chained calls, `this`, pointer/reference receivers,
     out-of-class definitions, compared with `lower-ref`.

5. **Constructors, member initializer lists and implicit construction**
   (`cxx_decl.rux`, `cxx_parse.rux`, `cxx_expr.rux`).
   - Parse constructors `C(...)` inside/outside class, initializer lists
     `: m(arg), ...` for scalar, class, reference members, and implicit default
     construction of class-typed fields; synthesize implicit default ctor calls at local
     declarations (`C c;`, `C c(args);`) by direct member construction when no user
     constructor exists, as FTLC does.
   - Constructor definitions are void functions named `C::C` with hidden `this` first;
     calls emit constructor/member-constructor calls before the rest of the statement.
   - Test: constructors with/without arguments, multiple initializers, nested class
     members, compared with `lower-ref`.

6. **Destructors and automatic local cleanup** (`cxx_stmt.rux`, `cxx_parse.rux`,
   `cxx_decl.rux`).
   - Parse `~C()` inside/outside class, user and synthesized implicit destructor
     `C::~C` with member destructor calls in reverse field order appended after the user
     body.
   - Track live local objects per block; insert destructor calls at block exit, before
     `return` (storing a non-void return value in a temporary first, as FTLC does), and
     before `break`/`continue` for objects above the loop depth; reverse construction
     order.  Match FTLC's duplicate after-return block-exit cleanup.
   - Test: nested scopes, loops with break/continue, early return, member destructors,
     compared with `lower-ref`.

7. **Function overloading** (`cxx_expr.rux`, `cxx_parse.rux`, `cxx_state.rux`).
   - Maintain overload sets for free functions, methods and constructors; matching
     declarations/definitions merge by parameter signature; distinct signatures get
     distinct function records sharing the qualified name.  Call resolution builds
     candidate list, ranks exact/promotion/conversion/ref binding, arity must match
     (variadic standard conversion), ambiguity/no viable exits 3.  Calls store the
     chosen function's model symbol on the call node so lowering prints/roots the right
     overload.
   - Test: `f(int)`, `f(double)`, `f(int,int)`, method and constructor overloads,
     compared with `lower-ref`.

8. **Static objects, printf/runtime ABI and cleanup** (`cxx_parse.rux`,
   `rux/ccsema/cxx_emit.rux`, `lower_func.rux`).
   - Build the FTLC global construction/destruction path for objects with constructors:
     `__ftl_global_init`, `main.user`, `main.statics`, `__ftl_static_seq`/guards,
     constructor/destructor calls and `__ftl_atexit_register`/`run_atexit_after` pattern
     as in FTLC IR.  Lower `printf` literal formats to the `__ftl_osb_take` /
     `__ftl_put_*` calls and positions used by FTLC for the supported format set.
   - Verify the translator's test programs (printf, classes, `this`, ctor/dtor, nested
     members, references, overloads, namespaces, global object) against `lower-ref`.
   - Test: all nine ported programs and C++ error cases (status 3, empty stdout).

9. **Integration, tests, documentation and translator removal**
   (`rux/ccsema/adapter.rux`, `rux/ccsema/corpus/cpp/`, `README.md`,
   `DRIVER-NEEDS.md`).
   - Wire the C++ parser into `adapter::read_unit` when C++ input is detected; add a C++
     corpus/check using `rux/pp --predef predef-cpp` and `lower` compared with
     `lower-ref` (and unsupported inputs exiting 3).
   - Document the `.cpp` driver path in `DRIVER-NEEDS.md`.
   - Delete `rux/ccsema/cpp/` and the old translator modules (`cpp_tok.rux` ...
     `cpp_emit.rux`), then run the full required check list and commit.
