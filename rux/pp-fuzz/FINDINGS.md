# pp-fuzz: differences between the port (rux/pp) and `ftlc -E`

Reference: FTLC 0.4.28 (`build/stage2`, `FTLC_NOCACHE=1`), read only. Port: `rux/pp/pp.rux` built by
`ruxc --lib=pp` in this worktree, not edited. Every comparison passes `--predef` (FTLC's `-dM` output for the
language of the file) and `-I inc`, as `rux/pp/check.sh` does. The per-language list matters: the port's output
changes with the list it is given (see 8).

`gcc` is 15.x, used only as a tie-breaker. Where gcc agrees with FTLC and not with the port, the port is at fault.
Where gcc agrees with the port and not with FTLC, the cause is most likely on the FTLC side. FTLC is still the
truth; the expected outputs are FTLC's.

## How to run

- `sh run.sh` (needs `TMPDIR` and `RUL_LANG`): rebuilds the port into `$TMPDIR/ppfuzz/pp`, reruns the 83 inputs in
  `cases/`, the 110 hand-written inputs in `hand/`, and the random batch `gen.py 1 300`. Exit 1 if FTLC no longer
  matches a stored `.expect`, or a case is now the same as FTLC (then update the case).
- `sh check.sh FTLC PP FILE...`: compare on any files. `sh fuzz.sh FTLC PP SEED COUNT OUTDIR [valid]`: generate,
  compare, and shrink each difference with `minimise.py` into `OUTDIR/min/`.
- `sh expect.sh FTLC`: rewrite `cases/*.expect` and `*.status` from FTLC (only when a new case is added).

## Results of the runs (last run of each)

| input set | files | same | different | both reject |
|---|---|---|---|---|
| `hand/` (hand-written, `hand_gen.py`) | 110 | 77 | 12 | 21 |
| `gen.py 1` (random) | 300 | 183 | 18 | 99 |
| `gen.py 2` (random) | 400 | 253 | 29 | 118 |
| `gen.py 3 valid` (random, fewer error paths) | 400 | 337 | 12 | 51 |

"both reject" is not compared beyond the fact that both fail. `cases/`: 83 inputs, all different
(`run.sh`: differs 83, same 0, reference changed 0).

The 71 differing random inputs (18 + 29 + 12) were shrunk by `minimise.py` (from `fuzz.sh`), and the 12 differing
hand inputs were shrunk by hand or with `minimise.py`. The shrunk inputs are in `cases/`: `fz1_*` (seed 1), `fz2_*`
(seed 2), `fz3v_*` (seed 3, valid), and `NN_*`, the hand-picked smallest form of each class listed below. The minimiser keeps only "still a
difference of the same kind", so some minimised inputs show a second, unrelated error (for example a stray `#ifdef`);
they are noted in the class they belong to, not counted twice.

## Findings

Each finding: the minimal input (in `cases/`), FTLC's output, the port's output, and what gcc does.
The file name in `#line` markers is the base name of the case.

### A. Output that differs and FTLC is not in doubt (`diff`, both accept)

1. **Empty argument of a function-like macro leaves a space** (`01_empty_arg_space.c`).
   `#define E(x) x` / `[E()]`. FTLC `[]`, port `[ ]`. Same for `[E( )]` and for `#define V(...) __VA_ARGS__` with
   `[V()]`. `[E(1)]` with `#define E(x)` is correct. gcc: `[]`.
2. **Paste of `,` and `(` in a variadic macro** (`27_paste_comma_paren_spacing.c`).
   `#define C(...)__VA_ARGS__##__VA_ARGS__` / `C((),)`. FTLC `(),(),`, port `(), (),`. FTLC and gcc print `(),(),`
   with no diagnostic. The port puts a space where the paste meets, and that is the only difference.
3. **Unterminated `"` in text prints FTLC garbage** (`10_unterminated_dquote.c`, `fz1_04_...`). Input `"` on a line.
   FTLC prints `"0200000"` (the same for `z "a`, `x \"`, `"abc`). Port prints `"` (the text). gcc keeps `"` and
   warns ("missing terminating \" character"). The `0200000` looks like a stale value in FTLC's lexer.
4. **Unterminated `'` in text** (`11_unterminated_squote.c`). `x 'a` FTLC `x '\000'`, port `x 'a`. gcc keeps `x 'a` and warns.
5. **Trailing `\` at end of file is kept by the port** (`05_backslash_eof.c`). The file is one `\` with no newline.
   FTLC prints nothing; port prints `\`. (`A \` with a newline after it is correct in both.) gcc prints `1 \`, so
   FTLC differs from gcc here.
6. **`#pragma message(...)` is echoed by the port** (`07_pragma_message.c`). FTLC consumes the line, prints a note on
   stderr (`'#pragma message: hi'`) and leaves a blank line. Port echoes `#pragma message("hi")` and a line marker.
   gcc echoes it, like the port. `#pragma foo(1)` is echoed by both.
7. **Stringify of a lone backslash is not escaped** (`21_stringify_lone_backslash.c`). `#define str(x) #x` /
   `str(\)`. FTLC `"\\"`, port `"\"` (not a string literal). gcc warns and drops the `\`. `str(\n)` and `str("\n")`
   agree.
8. **C++ alternative tokens are rewritten by the port, not by FTLC** (`08_alt_tokens.cpp`).
   `1 and 0 or not 0` in a .cpp: FTLC keeps `1 and 0 or not 0`, port prints `1 && 0 || ! 0`. This happens only
   when the predefined list defines `__cplusplus`. A C file given the C++ list is converted too; with the C list, or
   with no `--predef`, the port keeps the spelling. The port seems to take the language from `--predef`. gcc keeps
   `and` too.
9. **`#define and &&` in C++** (`09_define_alt_token.cpp`). FTLC does not expand `and` (it is an operator token
   there), port expands it to `&&`. gcc rejects the define ("`and` cannot be used as a macro name").
10. **Stringify of `#__VA_OPT__(x)`** (`23_stringify_va_opt.cpp`). FTLC `"x"`, port ` #x` (no expansion, `#` kept).
    gcc (C++26) prints `"x"`, like FTLC.
11. **Nested `__VA_OPT__`** (`24_nested_va_opt.cpp`). `__VA_OPT__(__VA_OPT__(x))` with `O(1)`. FTLC prints the inner
    one unexpanded (`__VA_OPT__(x)`), port prints `x`. gcc rejects it (ill-formed in the standard).

### B. Shifts (`#if`): FTLC gives the mathematical result, the port masks the count

The port seems to take the count modulo 64 (as x86 does). FTLC gives 0 for a shift count of 64 or more (except that
a negative value shifted right gives -1), and treats a negative count as the opposite shift: `1 >> -1` is `1 << 1`.
Probed with `#if (...) == k`:

| expression | FTLC | port |
|---|---|---|
| `(1 << 64) == 0` (`02_shift_64.c`) | true | false |
| `(1 << 64) == 1` | false | true |
| `(8 >> 64) == 0` | true | false |
| `(1 << 128) == 0`, `(1 << 1000) == 0` | true | false |
| `(-1 >> 64) == -1` | true | true |
| `(1 << -1) == 0` (`03_shift_negative.c`) | true | false |
| `(1 >> -1) == 2` (`22_shift_right_negative.c`) | true | false |
| `(-8 >> 70) == -1` | true | true |

gcc agrees with FTLC on `(1 << -1) == 0`, and warns about overflow for `1 << 64`.
Found also through fuzzing: `#if ~o<<0XFF` (the count is 255, `o` is undefined so the value is 0 and FTLC skips the
group). The port takes the group, expands `H` from `#define H )##"` and fails with `## does not give one token`.
The same class gives a diff for `#if ~o<<0XFF` with `H` in the group (`fz2`, seed 2).

### C. `#if` expressions: syntax errors are accepted by the port

FTLC rejects these; the port evaluates them. gcc rejects each of them too (checked for 12, 13 and 14).

12. **Two operands in a row** (`12_if_adjacent_operands.c`): `#if 1 2`. Port accepts. Also `#if X X`, `#if X = 2`
    (FTLC says "missing binary operator" or "missing '('"). A macro that expands to two tokens is the same case:
    `#define F 7 F` / `#if F`.
13. **Unbalanced `(`** (`13_if_unbalanced_open.c`): `#if (1`. Port accepts.
14. **Unbalanced `)`** (`14_if_unbalanced_close.c`): `#if n)`. Port accepts.

### D. `#line`

15. **Non-decimal number** (`15_line_hex.c`): `#line 0x10`. FTLC: `"0x10" after #line is not a positive integer`. Port
    accepts. gcc also rejects it.
16. **Number out of range** (`16_line_too_big.c`): `#line 2147483648`. FTLC: `line number out of range`. Port accepts
    and counts from it. gcc warns "line number out of range" and accepts (like the port). `#line 2147483647` is accepted
    by both.
17. **`#line 5 L"x"`** (`04_line_wide_string.c`). FTLC takes the file name as `x` (drops the `L`): `# 5 "x"`.
    Port: `# 5 "\"x"` (the name keeps a quote). gcc rejects (`not a valid filename`).

### E. Directives and `##`

18. **`## 42` at the start of a line** (`17_double_hash_line.c`). FTLC: `invalid preprocessing directive ##`. Port
    prints it as text. gcc also prints `## 42` as text (so gcc agrees with the port).
19. **Bad parameter lists are accepted** (`18_define_missing_comma.c`, `19_define_leading_comma.c`,
    `20_define_trailing_comma.c`). `#define X(z x)`, `#define t(,...) x`, `#define F(x,) x`. FTLC: `expected ',' or
    ')'` / `expected a parameter name`. Port accepts all three. gcc rejects all three. This version of the port
    rejects `#define F(1) x` and `#define F(x,x) x`, so corpus item 10 is out of date for those two.
20. **`__has_include(<...>)` looks in the current directory** (`06_has_include_angle_cwd.c`). With `cases/inc/a.h`
    present and `-I inc`, FTLC gives false for `<inc/a.h>` (the `-I` directory is `inc/`, so it looks for
    `inc/inc/a.h`). The port finds `inc/a.h` in the current directory. `__has_include("inc/a.h")` (quotes) is true in
    both. gcc gives false like FTLC.

### F. Pasting

21. **A string literal on the left of `##`** (`25_paste_string_left.c`): `#define X(a) "a" ## a` / `X(b)`. FTLC:
    `pasting ""a"" and "b" does not give a valid preprocessing token`. Port prints `"a"b`. gcc errors.
    Found also as `"\"" ## A`, `"A B" ## G` (fz1, fz2).
22. **`#` pasted with an identifier** (`26_paste_hash_ident.c`): `#define S() # ## N` / `S()`. FTLC: `pasting "#" and
    "N" does not give a valid preprocessing token`. Port accepts. gcc: `'#' is not followed by a macro parameter`.

### G. Found while fuzzing and not separately minimised

- `#ifdef` with no name is accepted by the port (`fz1_07_ifdef_no_name_cpp.cpp`, `fz1_09`). Known: corpus `c44`.
- `#define X(a,a)`, `#define F(1) x`: both reject (not a difference).
- `#embed` and `#assert`: both reject. `#elifdef`, `#elifndef`, `__has_c_attribute(...)`, `__FILE_NAME__` and
  `__STDC_VERSION__`: same as FTLC. These were probed in the scratch directory and not kept as cases.

## Not covered

- `-D`, `-U`, `-std=`, `OPTS:` lines: `check.sh` supports them, but the generator never emits them.
- Include files: only the three headers in `hand/inc` (`a.h`, `nested.h`, `lvl.h`) and `cases/inc/a.h`. No include
  recursion.
- Timing: each run has a 20 s limit; none was hit.
- Both-reject inputs are not compared (their messages and positions are not compared either).
- The random batches had no `#include` of system headers and no `__TIMESTAMP__`/`__DATE__`.
- Layout across blank lines and multi-line invocations was tested only through the random batches (one difference,
  which turned out to be class A3).
