# cclex fuzzing: differences between the Rux lexer and FTLC's lexer

Target: `rux/cclex/cclex.rux` (the port, not edited). Reference: `rux/cclex/ref/dump.cpp`, FTLC 0.4.28's own lexer
(`/tmp/.../ftlc-base`, read only), built with `ref/build.sh`. Both print one line per token. The reference output is
the truth; where the reference looks wrong against C++, that is noted but the case still stands.

Every difference below has a minimal input in `cases/` (`NAME.cpp`), the reference output (`NAME.expected`), the
port's output (`NAME.port`, empty when the port exits non-zero) and the port's exit status (`NAME.status`).
`./run.sh` reruns them. `./check.sh` makes fresh random inputs and compares them.

## Result

- 41 minimal DIFF cases (the port exits 0 with output that differs from FTLC), in 6 families.
- 45 minimal inputs where the port exits 3 (its documented "not covered" status). These are coverage gaps, not wrong
  output, and are listed under "Status 3" below.
- Nothing returned another exit status (no RUXERR).

## DIFF families

Each family gives the minimal input, what FTLC prints and what the port prints. "Likely" says which side looks wrong
against C++ (a reading, not a verdict).

### E. Decimal integer literals above 2^64-1 (5 cases: `E_int_overflow_*`)

`18446744073709551616` (2^64):
- FTLC: `integer literal 18446744073709551615 ... -1` (saturates to the largest u64)
- port: `integer literal 0 ... 0` (wraps modulo 2^64)

`92233720368547758081`: FTLC saturates to 18446744073709551615; the port prints 1 (wrapped).
`1000000000000000000000`: FTLC 18446744073709551615; the port 3875820019684212736.

Exact 2^64-1 (with or without `ULL`) and hex literals that overflow (`0x10000000000000000`) agree.
Likely the port: it must clamp decimal literals the way FTLC does.

### F. `<::` (1 case: `F_lt_colon_colon_01`, plus `a<::b` and `<:: ;` in `edge/`)

`<::` not followed by `:` or `>` (C++11 [lex.pptoken]) is `<` then `::`.
- FTLC: `<` `::`
- port: `[` (spelled `<:`) then `:` (wrong at both tokens)

`<::>` and `<:::a` agree. Likely the port: the special rule is missing.

### C. A string or char literal followed directly by an identifier (8 cases: `C_udl_after_literal_*`)

`""_` or `'f'_` or `""_x`. FTLC makes a user-defined-literal operator name:
- FTLC: `string literal ""` then `identifier operator""_` (col 1)
- port: `string literal ""` then `identifier _` (col 3)

So the port emits a bare identifier where FTLC makes `operator""_`. The port guesses instead of exiting 3. Likely the
port: it should exit 3 on a literal followed by an identifier, as it does for other unsupported cases.

### A. A multi-character or prefixed char literal after a suffixed integer (16 cases: `A_stale_suffix_spelling_*`)

`1U u'x'`, `1L 'ab'`, `1l'"x'`, `1L L'x'`, `1L<U'n'` (also `1U""u'x'` and `0L 'ab'`):
- FTLC: the char literal, kind `integer literal`, spelled as its value: `120`, `24930`, `8824`, `110`
- port: the same value, but spelled with the suffix of the earlier integer: `120U`, `24930L`, `8824L`, `110L`

A plain `'x'` after `1L` is fine, as is `u'x'` with no integer before it, and `1L '\n'`. The port keeps the suffix of
the last integer and reuses it for this token. Likely the port: a state leak (the suffix buffer is not reset for
these tokens).

### B. A number ending in a suffix or hex letter followed by `+`, `-` or `.` (6 cases: `B_suffix_then_punct_*`)

`1L.`, `1U.`, `1u.`, `0u.`, `0XE-`, `0xe+`:
- FTLC: `integer literal 1` (or `0XE`, `0xe` spelled from source), then `identifier operator""L.` (or `operator""-`,
  `operator""+`) at the same column
- port: `integer literal 1L` (or `14`), then `.` (or `-`, `+`)

`0x1+` agrees: the sign only forms a user-defined literal after a hex letter or a suffix. Likely the reference: C++
does not allow `.`, `+` or `-` in a suffix, so the port is right by C++ and FTLC is not. Needs a decision: follow FTLC
(the task rule) or report to FTLC's owner.

### D. A quote after a digit (5 cases: `D_digit_quote_udl_*`)

`1'b'x`, `1'b'S`, `0'b'u`, `5'a'4`, `1' 0'`:
- FTLC: `1'b'x` gives `integer literal 1'` (the quote is part of the spelling, value 1), then `identifier
  operator""b'x`. `1' 0'` gives `1` then `0` (col 4), taking the quote as a digit separator.
- port: `1`, then the char literal `'b'`, then `x`. `1' 0'` gives `1` then the char literal `' 0'` (value 8240).

The port follows C++ (a digit separator needs a digit after the quote). FTLC does not. Same decision as B.

## Status 3 (the port declines; 45 minimal inputs)

The port exits 3 on these, which is its documented behaviour. They are coverage gaps:
- A number glued to a letter or `_`: `5a`, `9R`, `1b`, `1i`, `1_`, `7L3` (20 cases). Some are legal C++ with
  a user-defined suffix; FTLC accepts them as a number then an identifier.
- An identifier or literal glued to a quote: `z""`, `o""`, `R""`, `""f""` (7 cases).
- Backslash before a newline or carriage return in the middle of a token, `"\9"`, `c\<LF>` (11 cases). The existing
  test `tests/s5/splice_between` covers only a splice between two tokens. In FTLC `a\<LF>b` lexes as the identifier `ab`.
- A universal character name inside a char or string literal, `'\u0041'` (3 cases).
- `#` at line start, `#error` (2 cases), and `1'` alone (2 cases).

## What was run

| run | inputs | DIFF | SAME | REFERR | UNSUP |
|---|---|---|---|---|---|
| seeds 2-6, 2000 each (`fuzz.py gen`) | 10000 | 64 | 866 | 6378 | 2692 |
| seeds 7-11, 2000 each | 10000 | 58 | 806 | 6453 | 2683 |
| seeds 1-5, 2000 each, plus the 59 `edge/` files (`check.sh`) | 10059 | 80 | 899 | 6405 | 2675 |
| seeds 12-13, 2500 each | 5000 | 25 | 385 | 3200 | 1390 |

The seeds 2-5 inputs are the same in the first and `check.sh` runs (same generator, same seed), so their counts are
not added together.

The 64 DIFF inputs of the first run minimised to 23 distinct inputs; the 58 of the second run to 15 (not all distinct
from the first). The 41 stored cases are the distinct minimal inputs of those two runs plus the seed-1 batch (17
DIFF, 8 distinct minimal). The 25 DIFF of seeds 12-13 minimised to 9 distinct inputs, all in the six families
below, and were not stored. `REFERR` means the reference rejected the input (a lexical error in FTLC, such as an
unterminated literal or `@`), so it is not compared. About 64% of the inputs were rejected; the generator is biased
toward valid text, but that is a real limit on coverage. The port's behaviour on invalid input is not tested here.

Minimisation: `fuzz.py triage` removes byte chunks, then every contiguous span, keeping the same class. It keeps the
same class, not the same family, so a shrunk input can move between families. The families were assigned by regex
on the minimal input and checked by hand.

## Commands

- `sh run.sh`: reruns the 86 stored cases. Exits 1 while any DIFF or RUXERR remains; UNSUP does not fail it.
  Needs `RUL_LANG` (it builds the port), or `CCLEX` to a built port. `REFDUMP` also checks the reference still gives
  the stored outputs.
- `sh check.sh [COUNT]`: compares `edge/` and five seeded batches (seeds 1-5 by default, `SEEDS` overrides). Exits 1
  on any DIFF or RUXERR. Needs `RUL_LANG`, and `FTLC` (the source tree) or `REFDUMP`.

Current result with `CCLEX` and `REFDUMP` built in scratch: `run.sh` gives 0 PASS, 41 DIFF, 45 UNSUP, and the
reference is unchanged for all 86 cases. `check.sh 2000` gives 80 DIFF, 899 SAME, 6405 REFERR, 2675 UNSUP over 10059
inputs (the 9 DIFF in `edge/` are in families A, C, E and F).

## Open questions for the user

1. The reference behaves oddly on families B and D. Is FTLC the truth there (port to match), or should these go to
   FTLC's owner as lexer bugs?
2. Should the port exit 3 on the literal-then-identifier case (C) and the suffix spelling case (A) instead of guessing?
   The task says never to emit a guess.
