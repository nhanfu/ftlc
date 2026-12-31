# float_phi_webs: unresolved cases

## 1. Non-zero raw i64 constant as a converted phi operand (port exits 3)

Tests: `tests/st_11_raw_const_operand.c`, `tests/st_12_raw_const_in_branch.c`.

Minimal C (st_11):

    double f(int n, double x) {
      long long v = 0x3FF0000000000000LL;
      for (int i = 0; i < n; i++) {
        double d = __builtin_bit_cast(double, v);
        v = __builtin_bit_cast(long long, d * x);
      }
      return __builtin_bit_cast(double, v);
    }

- FTLC: converts the phi web to f64. The raw i64 constant becomes an `FConst` whose
  `fimm` is the bit pattern reinterpreted as a double (`c->imm = o->imm` in the shared
  union), so the printed operand is `%.17g` of 1.0, i.e. `1`.
- Port: `ov`/`pass_fn` call `fail(3)` for any `Const` operand with `imm != 0`, so it refuses
  the whole input (exit 3, no output). Zero constants are handled (`set_zero_token`).
- Cause: the plain output needs the `%.17g` decimal text of an arbitrary double. rux has
  no float formatting, and an exact implementation needs arbitrary-precision decimal
  conversion (plus the `%g` exponent-notation rules for very large or small magnitudes).
- Ruled out: the constant is not dropped or mis-printed; the port refuses explicitly.
  Constants produced by `__builtin_bit_cast` of a double literal (st_07) are bitcasts of
  an `FConst` and are handled, so only raw integer constants hit this path.
- Would settle it: a rux helper that prints a double as `%.17g` (or at least the
  integer-valued subset, which is exact for |d| < 1e17).
