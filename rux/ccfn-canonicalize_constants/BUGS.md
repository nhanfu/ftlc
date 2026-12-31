# canonicalize_constants: unresolved cases

## 1. FConst is refused (exit 3)

Minimal C: `double f(void) { return 1.5; } int main(void) { return (int)f(); }`
(corpus: `ccir/tests/07_float.c`, `08_float_consts.c`, `23_vectors.c`, `31_casts.c`, `33_float_builtins.c`, `39_math.c`).

- FTLC: merges equal `FConst` values as well (the merge key is the op bit, the type, and the bits).
- Port: exits 3 when it meets an `FConst`, and writes no output. cmp.sh counts these as `unsupported`.
- Cause: the full IR text prints float constants in decimal (`FConst #1.5`), not as bits. Equal bit patterns cannot be
  recovered from the text in general (for example `-0.0` against `0.0`, NaN payloads, and the printer's rounding).
- Ruled out: none of the existing float tests are a diff; they are all refused, so the port never prints a wrong result
  for them. Making this work would need the exact bit pattern in the text (a change to the IRREF_FULL printer).
