# rux/cclint: warnings and lint of FTLC's C front end

Port of parts of `src/front/warnings.cpp` and `src/front/lint.cpp`. The reference is FTLC's own diagnostics.

```
ruxc --lib=$PWD/rux rux/cclint/cclint.rux cclint
(echo "file a.c"; ./cclint < a.c) | ccdiag          # ccdiag: rux/ccdiag
RUL_LANG=/path/to/rul-lang FTLC=/path/to/ftlc sh rux/cclint/check.sh
```

The output is what `ftlc --all-warnings -Wall -Wextra` reports for the checks below, as a ccdiag scenario. Exit status:
0 done, 3 the input is not covered (nothing printed), 4 a table is full.

## Checks

parentheses (assignment as a condition), self-assign, redundant-expr, duplicated-cond, duplicated-branches,
unreachable-code, unused-variable, unused-parameter, return-type, implicit-fallthrough, sign-compare, type-limits,
switch (on an enum), infinite-recursion, shift-count-overflow, shift-count-negative, array-compare, return-local-addr
(a returned address of a local), sizeof-pointer, uninitialized, format (printf and scanf families of <stdio.h>), array-bounds, int-division, discarded-qualifiers,
read-only-assignment.

Not ported: unused-function (needs the whole-program reachability of the lowering), the C++ checks, the warnings that
need the preprocessor, attributes or function pointers, `lifetime.cpp`, `-W` options, pragmas, the fix preview under a
help line and the closing count.

## Modules

`toks` (ccast's lexer plus the place of each token), `parse` (a C parser with places and types), `lint` (the checks),
`fmt` (printf and scanf), `ty`, `node`, `store`, `out`. ccast's tree keeps no source places, so cclint walks the tokens itself and reads only
`ccast.tok`.

## Not covered (status 3)

Preprocessor lines other than `#include`, bit-fields, anonymous struct members, function pointers, variadic builtins,
compound literals, designated initializers, attributes, C++. In a format argument, the result of a library function
that is not in the table of `parse.rux`.

## A ruxc trap met here

`ccast.tok` reads its `names` block with hard-coded offsets, which holds only when that block is the first data block of
the program. A program with its own data block moves it, and the lexer then stops knowing keywords. So `cclint.rux`
has no data block and uses `ccast.tok` first.

## A Rux trap met here

`&&` and `||` evaluate both sides. A field of a statement that is a statement only for one kind must be read under its
own `if`, or the walk recurses into an unrelated record (this was a stack overflow in an early version).
