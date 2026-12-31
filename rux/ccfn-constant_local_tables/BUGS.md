# constant_local_tables: unresolved cases

Both cases are refused by the port with exit status 3 (no output), as the header of
`constant_local_tables.rux` documents ("floating/vector constant fills"). FTLC changes the IR in both,
so the difference is real but not silent. Compare counts: these two files are the only "unsupported" entries.

## 1. Float table, F32 fill stores (`tests/st_15_float_table.c`)

```c
float f(int i) {
  const float t[4] = {1.5f, 2.5f, 3.5f, 4.5f};
  return t[i & 3];
}
int main(void) { return (int)f(2); }
```

- FTLC: the four `Store.f32 %1, <v>@%fc` fills of the `FConst` values are folded into one
  `GlobalAddr #-1` (16 image bytes) and the stores are removed.
- Port: `fill_bits` calls `fail(3)` for `FConst` operands (`constant_local_tables.rux`, `fill_bits`).
- Ruled out: the port has no float arithmetic. The IR text prints an FConst as a decimal (`FConst #1.5`), so the
  bits FTLC uses (`std::bit_cast<u32>(f32_value(fimm))`, the double rounded to float) need a correctly rounded
  decimal-to-float conversion, which is not implemented. The `irlib` reader does not expose `fimm` as bits.

## 2. Vector-of-double table via SLP (`tests/st_21_slp_v2f64_var_index.c`)

```c
double f(int i) {
  const double t[4] = {1.0, 2.0, 3.0, 4.0};
  int k = i & 2;
  return t[k] + t[k + 1];
}
int main(void) { return (int)f(2); }
```

- FTLC (no `IRREF_PREP` needed): folds the `f64` `FConst` fills into a `GlobalAddr` image and changes the function.
- Port: exit 3 from the same `FConst` fill path as case 1.
- The image needs the f64 bit pattern of each `FConst`, which the port cannot compute from the printed decimal
  (same problem as case 1).

## Not verified by a test

- `is_ivec` (used for the Load result type and Store memory type) omitted `V2F64` (type 6), which FTLC's
  `is_vec_ty` counts as a vector. It is now included. The port cannot be driven to this case from FTLC IR text:
  it exits 3 on a `v2f64`-typed result, and a `v2f64` store of a constant is not well-typed IR. So no test exists.
