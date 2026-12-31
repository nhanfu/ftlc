# rux/cclint: warnings and lint of FTLC's C front end

Port of parts of `src/front/warnings.cpp` and `src/front/lint.cpp`. The reference is FTLC's own diagnostics.

```
ruxc --lib=$PWD/rux rux/cclint/cclint.rux cclint
(echo "file a.c"; ./cclint a.c < a.c) | ccdiag          # ccdiag: rux/ccdiag
RUL_LANG=/path/to/rul-lang FTLC=/path/to/ftlc sh rux/cclint/check.sh
```

A file with preprocessor lines other than `#include <...>` (a quoted include counts) is read through `ccpp`, the preprocessor of
`rux/pp` with the places of the tokens as its output (`rux/cclint/pp`):

```
RUL_LANG=/path/to/rul-lang sh rux/cclint/pp/build.sh ccpp
: > empty.c; ftlc -E -dM empty.c | grep -v '^#define _Noreturn ' > predef.h
./ccpp --predef predef.h a.c > a.rec && cat a.rec a.c | ./cclint
```

The output is what `ftlc --all-warnings -Wall -Wextra` reports for the checks below, as a ccdiag scenario. Exit status:
0 done, 3 the input is not covered (nothing printed), 4 a table is full.

## Checks

parentheses (assignment as a condition), self-assign, redundant-expr, duplicated-cond, duplicated-branches,
unreachable-code, unused-variable, unused-parameter, return-type, implicit-fallthrough, sign-compare, type-limits,
switch (on an enum), infinite-recursion, shift-count-overflow, shift-count-negative, array-compare, return-local-addr
(a returned address of a local), sizeof-pointer, uninitialized, format (printf and scanf families of <stdio.h>), array-bounds, int-division, discarded-qualifiers,
read-only-assignment, padding, deprecated-declarations, unused-result (warn_unused_result).

`cclint NAME < FILE.c` takes the input's name for the messages that give a place in it.

Not ported: the C++ checks, the warnings that
need the preprocessor, attributes or function pointers, `lifetime.cpp`, `-W` options, pragmas, the fix preview under a
help line and the closing count.

FTLC 0.4.28 reports no unused-function for a `.c` file, so cclint has none.

## Modules

`toks` (ccast's lexer plus the place of each token), `parse` (a C parser with places and types), `lint` (the checks),
`fmt` (printf and scanf), `ty`, `node`, `store`, `out`. ccast's tree keeps no source places, so cclint walks the tokens itself and reads only
`ccast.tok`.

## Not covered (status 3)

Preprocessor lines in the plain input; through `ccpp`, pragmas, and a diagnostic or a function body in an included file (its declarations are read). In both: statement expressions, inline asm with operands (a clobber list alone is read), functions declared through
parentheses, attributes that could change a check (`unused`, `format`, `cleanup` ...), C++. Also a program whose check
needs a name FTLC has and cclint does not: a function or anonymous struct type in a message, the size of a packed struct, a header's struct or constant that is not
in the tables of `parse.rux`, and a format argument from a library function that is not there.

## Builtins and variable arguments

`va_list`, `va_start`, `va_arg`, `va_end`, `va_copy` and their `__builtin_` names are read as FTLC's header has them.
`__builtin_name` is the library function `name`, or has a type from the tables `BINT`, `BFLOAT` and the others in
`parse.rux`; `BATNAME` lists the builtins whose diagnostics FTLC places at the name. `offsetof`,
`__builtin_bit_cast`, `__builtin_types_compatible_p`, `__builtin_choose_expr`, `_Alignof` and `_Generic` are read in
`special_form`.

## How the preprocessor is used

`rux/pp` is compiled unchanged, except that `build.sh` puts `cclpos.rux` in the place of its output part. A token of a
macro has the place of the macro's name, as in FTLC, and cclint knows it from the source not showing its text there.
The lint checks that FTLC drops for macro code (`lint_macro_free`) drop it too.

## A ruxc trap met here

`ccast.tok` reads its `names` block with hard-coded offsets, which holds only when that block is the first data block of
the program. A program with its own data block moves it, and the lexer then stops knowing keywords. So `cclint.rux`
has no data block and uses `ccast.tok` first.

## A Rux trap met here

`&&` and `||` evaluate both sides. A field of a statement that is a statement only for one kind must be read under its
own `if`, or the walk recurses into an unrelated record (this was a stack overflow in an early version).
