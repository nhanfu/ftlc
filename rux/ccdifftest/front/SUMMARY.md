# Front-end and tool ports against FTLC 0.4.28

Port: rux-port at 5cc44b8. Each line is a directory here with a reproducer and NOTES.md. All were run again before listing.
"e2e" means that a program built with rux/ccdriver/ftlc-rux.sh also gives the wrong result, with no error.

## Bugs

| directory | module | severity | what happens |
|---|---|---|---|
| ccast-labeled-substatement | ccast (stmt) | HIGH, e2e | `if (a) L: x;` : the labelled statement falls out of the if/else/while/switch body; a while loop hangs |
| ccast-u64-literal-is-int | ccast (expr) | HIGH, e2e | `18446744073709551615` and `0xffffffffffffffff` (also with `u`) get type int, value -1 |
| ccast-neg-no-promotion | ccast (expr) | HIGH, e2e | minus on a constant of type _Bool, char or short is not promoted: `-(unsigned char)200` is 56 |
| ccast-bitfield-promotion | ccast (expr) | HIGH, e2e | a narrow unsigned bit-field stays unsigned: `g.bu - 1 < 0` is false |
| ccsema-static-init-unnamed-bitfield | ccsema (static init) | HIGH, e2e | static initializers of a struct with an unnamed bit-field store wrong values |
| cclex-int-suffix-before-sign | cclex | HIGH | `5u+1` gives `5`, `operator""u+`, `1` (cclex only; ccast has its own lexer) |
| cclex-extended-float-suffix | cclex | HIGH | `1.0f16`, f32, f64, f128, bf16 give a false `operator""f16` token |
| ccast-alignas-ignored | ccast (decl) | MEDIUM, e2e | `_Alignas` is read and dropped: wrong struct size and variable alignment |
| ccast-braced-string-init | ccast (initlist) | MEDIUM, e2e | local `char v[3] = {"ab"};` stores a pointer byte, not the text |
| irlib-nan-inf-call-operand | irlib | MEDIUM | `Call @isnan nan@%1` in the full format: the operand is read into the callee name |
| ccast-hexfloat-exponent | ccast (fhex) | MEDIUM | tree dump prints `p+023` for `p+1023` (programs are right) |
| cclex-template-disambiguator | cclex | MEDIUM | `x.template f` keeps the token `template`; FTLC drops it (only on text not from `ftlc -E`) |
| ccast-tagged-anonymous-member | ccast (decl) | LOW | `struct B { struct A; }` declares a member; in FTLC it does not |
| ccast-ub-constant-folds | ccast (expr) | LOW, e2e | out-of-range constant shifts and float to int conversions (undefined in C) fold to other values |
| ccast-tree-shape | ccast | LOW | several trees with the same meaning but another shape (constant `\|\|`, `?:`, `+1`, `!p`, ...); `sizeof(function)` is 8, not 1 |
| ccfixit-overlapping-edits | ccfixit | LOW | overlapping edits in one diagnostic: here FTLC itself corrupts the file; the port does not copy that |
| increport-duplicate-warning | ccincreport | LOW | the same warning is printed twice for a repeated edge; FTLC drops the second |
| cclex-ppnumber-tail | cclex | LOW | `0xe+1`, `1u.x`: only one character after the sign or point goes into the suffix |
| cclex-float-overflow-spelling | cclex | LOW | `2e308f` is spelled as in the source, FTLC writes `inff` |
| cclex-splice-line-count | cclex | LOW | wrong line and column after a prefixed character literal and a backslash-newline |
| cclex-alt-token-before-hash | cclex | LOW | `or#b`: `or` is an identifier, not `\|\|` |

Already recorded in ccdriver/LOWER-BUGS.md and seen again, not counted: `long double` is 8 bytes.

## Existing tests (0.4.28 reference): all pass except cclex-fuzz/check.sh

cclex 93; cclex-fuzz stored cases 86; ccparse expr 63; corpus 164 reference and 162 port (2 unsupported: statement expression, VLA);
ccstruct 420; ccsemver 56; cchash 46; ccformat 33; ccdiag 43; ccdiagopt 139 + 10; ccfixit 65; cclisting 6; mkimage 33;
mkembed 23; ccvscode 14; ccincreport 16; ccfacts 38; cclocals 19 + 500 seeds; ccir 88 + 82; irlib 98 files in each of 5 checks.
cclex-fuzz/check.sh 1000: 40 DIFF of 5059 inputs (898 same, 932 status 3, 3189 rejected by FTLC). Those minimised are the cclex bugs above.
Checks not run here because they need build/rtmemo: the real rtmemo records of mkembed.

## Beyond the existing tests (byte for byte)

| module | inputs | result |
|---|---|---|
| ccdiag | 11500 random scenarios on real sources | all same |
| cclocals | 10000 seeds, 1 in 7 mutated | all same |
| ccfixit | 8000 random cases with file trees | all same but 74 (72 re-tested: all overlapping edits) |
| ccfacts | 5000 random records | all same but 4 refused: numbers written `+8` or ` 6`, which the reference accepts |
| ccincreport | 12000 graphs, 566 real files | same but repeated edges, and map-less inputs whose finding is past the end of file 0 |
| ccdiagopt | 5000 option lists | all same or refused; the reference's dummy input shows in the text of a last `--color` |
| ccstruct | 5600 graphs | 3891 same, 1709 over the block limit (status 3) |
| ccsemver, ccformat, cchash | 209, 157, 347 files | all same (one hash input is 300 MiB) |
| cclisting | 501 FTLC and clang executables (no PIE) | same or status 3. For clang PIE files 135 differ (addresses under 0x10000), which FTLC never makes |
| mkembed | 120 changed source trees, 9 targets | all same |
| ccir, irlib plain | 656 IR texts, -O0 to -O3 | all same |
| irlib full, consts, cfg, edit | 1122 dumps each | same but the nan/inf bug; 63 status 3, all C++ files (checked one: a global name with a space, `is_error_code_enum<unsigned long>::value`, is refused) |
| cclex | 78 preprocessed files (85 MB, with FTLC's unity.cpp) | 77 same; the clang -E text of unity.cpp stops with status 3 |
| cclex | 1856 headers and FTLC sources, directives removed | 1493 same; the differences are macros that FTLC's lexer expands (`__cplusplus`, `__const__`) and `template` |
| ccast | more than 30000 random expressions, functions, layouts, declarators and strings; 487 real C files | the ccast bugs above; no other difference after they are filtered out |
| ccast, ccdiag, ccfixit, ccdiagopt, cclex | about 250 oversized inputs | no crash, hang or silent truncation: always the right output, status 3 or 4 |

Not done: input that FTLC rejects (the ports often accept it, for example a non-constant global initializer); the C++ mode of ccast.
