# merge_constant_stores

`merge_constant_stores.rux` is `rux/ccir/ccir.rux` (IR text reader and printer) with one pass added between
parsing and printing: `merge_constant_stores` from `src/ir/storemerge.cpp` (FTLC 0.4.28). It reads the IR printed
by `irpass-ref merge_constant_stores FILE.c --before`, runs the pass on every function, and prints the result in
FTLC's text format.

## What is ported

- `merge_constant_stores`, `const_bits`, the group flush, and the scan of each block (store, load, barrier).
- `base_offset` with one Add level, `ends_by`, `word_width`, `int_ty_of_width`.
- The new stores are placed before the group's last store; the stores they replace are dropped.
- Constant operands are printed as `K_ICONST` numbers. A 4-byte word is sign-extended to i32, as FTLC's I32
  constants print (`Store.i32 %1, -559038737`).

## Not ported (exit 3)

- Float stores whose value is a number (`FConst`): `Store.f32`/`Store.f64` of a literal. The printed text does not
  tell `FConst` from `Const`. Seen in `rux/ccir/tests/23_vectors.c`.
- A merged chunk whose address is not the base or an existing piece's address now gets a new Add (`new_add`, the
  fresh id is above the function's largest id). Its number can differ from FTLC's next_id, so the comparison matches
  after renumbering only (`st_unaligned_chunk.c`, `st_unaligned_two.c`).
- Address operands that are not values, and integer operands that are not plain integers.

## Left out on purpose

- `fresh_loads`: every load ends a group in both FTLC branches, so the flag has no effect on the IR.
- `lifetime` stores and `dead` flags from earlier passes are not printed, so they are assumed clear.
- TBAA is ignored by the pass; the new stores have TBAA 0 (`TbaaAny`).

## Tests

`tests/t*.c` are small C programs where the pass changes the IR (or leaves it unchanged, t4 and t7).

`tests/st_*.c` add edge cases (negative and high-bit constants, overlapping and negative offsets, overwrites,
branches, calls between stores, unaligned chunks that need a new Add, 64-bit chunks that cost two). Every one is
changed by FTLC.
