# ccparse corpus report: rux/ccparse/expr and rux/ccparse/stmt

Corpus: `rux/ccparse-corpus` (164 files: 65 `d` declarations, 61 `e` expressions, 38 `s` statements).
Parsers: `rux/ccparse/expr/expr.rux` and `rux/ccparse/stmt/stmt.rux`, built unchanged with
`ruxc` (the develop-merge build). No parser or expected file was changed.
Expected outputs are FTLC 0.4.28 truth as recorded in the corpus.

## 1. Literal run: whole corpus files as input

`sh rux/ccparse-corpus/run.sh PARSER` (the task's first request):

| parser | same | different | unsupported (exit 3) |
|--------|-----:|----------:|---------------------:|
| expr   | 0    | 0         | 164                  |
| stmt   | 0    | 0         | 164                  |

Neither parser accepts a translation unit. `expr` reads one expression, and `stmt` reads the statements of
one function body (identifiers `a`..`d`), so every whole file exits 3. This literal run measures input format,
not missing C features, so the rest of this report runs each parser on the input it does accept.

## 2. Per-file run on the parser's own input

`rux/ccparse-report/run_report.sh EXPR STMT` (per-file results: `results.tsv`) does this for each file:

- If the expected output has more than one `func` (a file that also defines another function), the file is not
  run: the parser has no function definitions. Result `blocked-extra-functions`.
- Otherwise the one-line body of `int main(void) { ... }` is fed to `stmt`, and its output is compared with the
  `Block` under `func main` in the expected file (dedented by 4). Output of `stmt` is compared byte for byte.
- `same-after-dropping-else-step`: identical after removing `Else`/`Step` lines from the parser output
  (see section 4).

`expr` was also run on the `return EXPR;` expressions of the `e` files, as a separate check: 31 parse, 28 are
identical to the expected Return tree and 3 differ (e03, e50, e53, the same three as in the table). Its 30
other files are the expression-only ones with a literal, subscript, member, deref, sizeof or other
unsupported form, plus assignment statements that are not a return. The table uses `stmt`, which covers
the statements too.

| group | files | same | same after dropping Else/Step | differs | unsupported | blocked (other functions) |
|-------|------:|-----:|------------------------------:|--------:|------------:|--------------------------:|
| d     | 65    | 11   | 0                             | 13      | 29          | 12                        |
| e     | 61    | 39   | 0                             | 3       | 19          | 0                         |
| s     | 38    | 10   | 8                             | 0       | 16          | 4                         |
| total | 164   | 60   | 8                             | 16      | 64          | 16                        |

"Same" is a strict pass only for the e and s files. The 11 d-file passes are bodies such as `return 0;` that
match, while the declaration in the file (typedef, const, struct, storage class, etc.) is never parsed. They are
declaration-only passes and should count as failures for the declaration feature.

## 3. Missing features, most files blocked first

Each non-passing file is counted once, under the construct that blocks it. The corpus has one feature per file
by design, and the bodies checked above confirm the category in each case. Some files could be blocked by more
than one thing, so the counts show the feature each file is named after, not every construct it contains.

| rank | feature missing (or wrong) | files | where |
|-----:|----------------------------|------:|-------|
| 1 | Function definitions other than `main` (the parsers take one body, no definitions) | 16 | d: d07 d17 d18 d21 d24 d28 d29 d44 d47 d54 d57 d65; s: s04 s05 s26 s32 |
| 2 | Struct / union / enum member access and their declarations (`.`, `->`) | 14 | d: d33 d35 d36 d37 d38 d39 d40 d43 d49 d51 d58 d59; e: e10 e11 |
| 3 | Declarations not parsed at all; body-only match hides it | 11 | d05 d06 d08 d09 d10 d26 d45 d52 d61 d62 d63 |
| 4 | Wrong output: every identifier is `int`, calls return `int`, enum constants are variables, `const` is not folded | 13 | d02 d03 d04 d16 d19 d20 d25 d27 d34 d41 d42 d53 d56 |
| 5 | Array subscript and array declarators (`[]`) | 10 | d: d11 d12 d13 d14 d15 d23 d32 d48 d50; e: e09 |
| 6 | Local declarations inside a block (`int x = ...;`, struct/enum/union/typedef locals) | 10 | s: s13 s23 s24 s25 s27 s28 s29 s30 s31 s34 |
| 7 | Pointer dereference (`*p`, `*f()`, `*(T*)`) | 7 | d: d22 d31 d55 d60 d64; e: e48 e49 (address-of) |
| 8 | `sizeof` | 5 | d: d01 d30; e: e54 e55 e56 |
| 9 | Initializer lists, designated initializers, compound literals | 4 | e: e57 e58 e59 e60 |
| 10 | Literals other than decimal ints (hex, char, string, float) | 4 | e: e02 e04 e05 e06 |
| 11 | `switch` / `case` / `default` | 4 | s: s16 s17 s18 s39 |
| 12 | `goto` and labels | 2 | s: s21 s22 |
| 13 | Casts to pointer or to other integer types (`(long)`, `(short)`, `(int *)`) | 2 | e: e51 e52 |
| 14 | Statement expression `({ ... })` | 1 | e61 |
| 15 | `auto` / `register` storage class | 1 | d46 |
| — | Octal literal read as decimal (`052` gives 52, FTLC gives 42) | 1 | e03 (wrong output) |
| — | Cast of a `double` identifier is dropped (identifiers are assumed `int`) | 2 | e50 e53 (wrong output) |

Rank 4 and the two wrong-output rows are not missing features: the parser accepts those inputs and prints a
different tree (exit 0). They are listed here because they block the file just as much.

## 4. Corpus defect (not a parser bug)

The eight `s` files with `if`/`else` or a `for` step (`s07 s08 s09 s12 s15 s20 s35 s38`) differ from their
expected files only by `Else` and `Step` lines. The corpus reference dump (`rux/ccparse-corpus/ref/dump.cpp`)
does not print `els` or `step`, but `rux/ccparse/ref/dump.cpp` does. FTLC's own IR keeps the else branch: for
`s07_if_else.c`, `FTLC_NOCACHE=1 stage2 --emit-ir` has `b1` storing `2` and `b2` storing `1`. For the `for` step,
FTLC's IR for `s12` is consistent with the step running (it stores 10 to `i`), but I did not check it in detail.
The expected files therefore omit real parts of the tree, and I did not edit them, as the task requires.

## 5. Checks run

- `ruxc` builds: `expr.rux` and `stmt.rux` built with exit 0.
- `run.sh` literal runs: both parsers, 164 unsupported each (section 1).
- `run_report.sh expr stmt`: 164 files; per-file results in `results.tsv` (section 2).
- Output identity: body runs are compared with `cmp`; the 60 `same` results include the 11 declaration-only ones.
- Parser behaviour probes (not changed): `printf 'return zz;' | stmt` gives `Var zz : int`, exit 0 (unknown
  identifiers are treated as `int`); `return 052;` gives `Int 52`, exit 0; `return 0x2a;` exits 3.
  These are silent wrong outputs where the unsupported-input rule (exit 3) would be safer.
- FTLC: `stage2 --emit-ir` run on `s07_if_else.c` and `s12_for.c` (no C++ build).

## 6. Unfinished

- Only the body of `int main(void)` was run per file. Files with other functions (16) are not run. A
  function-definition parser would be needed before they could be measured.
- Declaration files (d) are not measured as declarations: the parsers have no declaration entry point. The
  table counts them by the feature in their name.
- Identifier typing is not checked against declarations. Results on d-files depend on that and are not
  reliable as feature coverage.
- The corpus `ref/dump.cpp` should print `Else` and `Step` (as `rux/ccparse/ref/dump.cpp` does), and the eight
  affected expected files should be regenerated from FTLC by whoever owns the corpus. Not done here.
- The silent `int` default for unknown identifiers and the octal bug are for the parser owners.
