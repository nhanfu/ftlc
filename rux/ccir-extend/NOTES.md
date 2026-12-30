# extend.cpp in Rux

`ccir-extend.rux` reads FTLC `--emit-ir` text (the same parser/printer as `rux/ccir/ccir.rux`), runs the passes of
`src/ir/extend.cpp` on each function, and prints the result.  The reference is FTLC 0.4.28.

## What is ported

All functions of `src/ir/extend.cpp`:

- `fold_load_extensions(Function&, bool&, bool&)` and its work list overload (with `cross == false`, the call made
  from the main optimisation pipeline);
- `load_extension_candidate` (the predicate is inlined in the same form);
- `fold_extensions` (`ExtFolder`: known-zero analysis, extension folding, constant-chain folding, dead pure cleanup,
  sinking);
- `narrow_low_half_arith` (low-half demand propagation, `worth`, narrow rewriting);
- `zero_extend_unread_signs` (including the `And`/`ZExt8`/`ZExt16` cleanup);
- `drop_undemanded_extensions` (reverse demand/use propagation and dropping);
- `split_chain_sign_loads` (use lists, low-use collection, pointer-chain checks, phi splitting).

The driver calls them in the order of `src/ir/pipeline.cpp` around the extend group:

```
fold_load_extensions(f, exts, low_halves)
if exts: fold_extensions(f)
if low_halves: narrow_low_half_arith(f)
sx = has_sign_extended(f)
if sx: zero_extend_unread_signs(f)
zx = any ZExt8/ZExt16
if zx: drop_undemanded_extensions(f)
if zx and not sx: sx = has_sign_extended(f)
if sx: split_chain_sign_loads(f)
```

Helpers from `ir.h`, `builder.h`, `cfg.h`, `util.h` and `x86_vops.h` used by the pass are ported: `ty_size`,
`widenable`, `unsigned_magic64` (64-bit only computation needed by `urem_shape`), `x86_vop_mask_lanes`,
`IRBuilder` placement (`at`, `at_index`, `before_terminator`, `entry_const`), `Replacer`, operand-use counting,
`compute_rpo`, `compute_dominators`/`dominates`, `remove_pred` (including phi operand erase), `drop_dead`,
`eliminate_dead_code`, and the definition of `is_ext`, `is_compare`, `is_int_compare`, `has_side_effects`, `pure`.

`compute_rpo` and `compute_dominators` are called from the sinking part of `fold_extensions` just as in the C++
pass; block order, block ids, branch targets and printed predecessor ids follow that reordering.

## What is not ported / where the program exits with status 3

The IR text does not contain all fields of `Inst`, `Function` and `BasicBlock`.  The program never guesses; when a
needed value is absent it exits with status 3 (no output is written):

- **Boolean load flag.**  `Inst::boolean` is not printed.  It is known false whenever `mem_signed` is true (a `_Bool`
  is unsigned), which covers the tests in `zero_extend_unread_signs` and `split_chain_sign_loads`.  In
  `ExtFolder::known_zero`, `transfer(Load)` distinguishes `Load.i8` result `i32` with `mem_signed == false` between a
  `_Bool` load (bit 0 known zero) and an `unsigned char` load (bits 8.. known zero).  When that ambiguous load is
  reached, the program exits 3 instead of choosing one.  (The `fold_load_extensions` fusion of `ZExt8`/`ZExt16` into
  the load runs before this and does not need the flag.)
- **Callee attributes (`pure_call`).**  `eliminate_dead_code` treats a `Call` as a root only when it is not pure;
  function attributes are not printed.  The Rux code marks all side-effecting ops except `Call` and all `Arg` as
  roots, then checks whether every `Call` is reachable from those roots.  If a `Call` would not be live without
  being a root, its purity would decide whether it is deleted, so the program exits 3.  (A `Call` used by a root,
  e.g. a `Ret` or a `Store`, is marked live and needs no attribute.)
- **`crossing` / the second `fold_load_extensions(..., cross = true)` call.**  The later lowering-stage call in
  `pipeline.cpp` depends on `Inst::crossing` and `f.cross_users`; those fields are not in the text.  The standalone
  program runs the main-pipeline call (`cross = false`) only; if the internal `cross` path is requested it exits 3.
- **Fresh instruction ids.**  `Function::next_id` is not printed, because constants and deleted instructions consume
  ids but are not printed.  New instructions created by the pass receive fresh ids starting above the largest
  printed instruction id seen in the function.  Original operand constants keep their exact text spelling.  This is
  the one place where output can differ from FTLC in the numeric ids of newly created instructions when the hidden
  `next_id` had larger gaps.
- **Profile data.**  The `profiled` branch in `compute_rpo` (`measured_share`) has no input field; the normal
  (unprofiled) RPO order is used.
- **`nsw` / other unprinted UB flags.**  The pass clears `nsw` once in `drop_undemanded_extensions`; it is not used
  in a decision and not printed.

Input parse errors and unsupported text still exit 3 as in `ccir`; arena exhaustion exits 4.

## Small C programs on which the pass changes the IR

Compile with `ftlc --emit-ir` (usually `-O3`; some need `-O2`/`-O3` because the extension and address-chain passes
must have run first).  The exact IR depends on the FTLC commit, but these are the shapes `extend.cpp` targets:

1. **`fold_load_extensions` — load + narrow extension fused into one signed/unsigned load**
   ```c
   int get(unsigned char *p, signed char *q) {
     return *p + *q;
   }
   ```
   An `int` result built from `Load.i8` + `ZExt8` (or `Load.si8` + `SExt8`) used by one `ZExt`/`SExt` to `i64`
   becomes a single wider load: `ZExt8`/`SExt8` disappear and the load type/memory width becomes `i64`/`i32`.

2. **`fold_extensions` — extension range folding, widening, sinking**
   ```c
   unsigned f(unsigned x) { return (unsigned char)(x & 0xff); }
   int g(signed char *p) { return *p & 0xff; }
   int h(int x) { return (int)((unsigned)x >> 24); }
   ```
   `ZExt8` of an `i32` value known to have bits 8..31 set, or `SExt16`/`SExt8` of a value whose sign bits are known,
   is replaced by its operand; `ZExt`/`SExt` of a `Trunc`/`And`/`Or`/`Xor`/`Add`/`Shr`/`Sar` chain can widen into
   `i64` (`wide`); narrow extensions of `Add`/`Sub` low-byte sums get their operands narrowed; and remaining
   narrow extensions can be sunk into the block of their last use.

3. **`narrow_low_half_arith` — `i64` arithmetic whose low half feeds a truncating use is narrowed to `i32`**
   ```c
   int add_i32(int *a, int *b) {
     long long x = (long long)*a + *b;
     return (int)(x * 3);
   }
   ```
   With widened `Load.i32 -> i64` / `SExt i32->i64` operands under `Trunc` or a small store, `narrow_low_half_arith`
   creates `i32` `Add`/`Mul` nodes and replaces the `Trunc`/store value.

4. **`zero_extend_unread_signs` — signed loads/SExt whose sign bit is never read become unsigned zeros**
   ```c
   unsigned char pack(signed char *p, unsigned char *q) {
     *q = *p;              /* store an i8 value: sign of the load is not read */
     return (unsigned char)*p; /* & 0xff or ZExt8 only reads low 8 bits */
   }
   ```
   `Load.si8` becomes `Load.i8`, `SExt i32->i64` becomes `ZExt`; later `And xx, 0xff` or `ZExt8` of an unsigned
   `i8`/`i16` load is folded to the load itself.

5. **`drop_undemanded_extensions` — unused upper bits of `ZExt8`/`ZExt16` are dropped**
   ```c
   void mix(unsigned char *p, unsigned char *q) {
     *q = (unsigned char)(*p + 1); /* the result is stored as i8, only low 8 bits read */
   }
   ```
   A `ZExt8`/`ZExt16` operand of `Store.i8`, `Store.i16`, `Trunc`, `Shl` (shift count operand), etc. whose demanded
   bits stay below the extension width is replaced by its operand directly.

6. **`split_chain_sign_loads` — signed narrow loads in a pointer/phi chain split into an unsigned load + sign extend**
   ```c
   struct Node { struct Node *next; signed char v; };
   int sum(struct Node *p) {
     int s = 0;
     while (p) { s += p->v; p = p->next; }
     return s;
   }
   ```
   When an `si8`/`si16` load feeds both pointer/offset arithmetic (which only wants the raw bits) and a sign
   extension in a loop phi, the pass produces an unsigned `Load.i8`/`Load.i16` plus an explicit `SExt8`/`SExt16`
   for the signed consumers, splitting the phi chain.

7. **Status 3 examples**
   ```c
   unsigned char g;
   int f(void) { return g + 0; }          /* if the extension analysis reaches the unsigned-i8 load */
   extern int ext(int);
   int h(int x) { return ext(x) + 1; }    /* Call not used by a non-Call root, and dead_code runs */
   ```
   The first can hit the missing Boolean flag, the second the missing `pure` attribute when dead-code elimination is
   reached by one of the passes.
