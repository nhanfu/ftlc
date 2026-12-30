# irlib: the FTLC IR module for Rux passes

`irlib.ir` (file `rux/irlib/ir.rux`) reads FTLC's IR text, keeps it in arrays, and prints it back in the plain format
(FTLC's `IR::print`, as `rux/ccir` prints it). A pass is a program that uses the module: it reads the IR, changes it
with the functions below, and prints it. Its own code is only the pass.

The reader, the data layout and the printer are those of `rux/ccfull/ccfull.rux`. The full IR format
(`IRREF_FULL=1 irpass-ref PASS FILE.c --before`) and the plain one are both read.

## Build a pass

```
RUXC=/home/nhanjs/projects/rul-wt/develop-merge/rux/build/ruxc
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-irlib \
  $RUXC --lib=/home/nhanjs/projects/ftlc-oc/w-irlib/rux rux/ccfn-NAME/NAME.rux OUT
```

Run from the worktree root. `--lib=<worktree>/rux` is the folder that holds `irlib/ir.rux`, so `use irlib.ir` finds it.
The program is `rux/ccfn-NAME/NAME.rux`. Without that `--lib`, `use irlib.ir` finds no file and the build fails. Set `TMPDIR` to
a private directory.

Test a pass with the corpus (the output of `cmp.sh` is one line):

```
EXTRA=$PWD/rux/ccfn-NAME/tests TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-irlib \
  /home/nhanjs/projects/ftlc-oc/_run/cmp.sh NAME OUT
```

Check the module itself (read then print, the same bytes on every input): `sh rux/irlib/check.sh`.

## A pass program

```
cap STDIO|DIVERGE          # the module reads stdin and exits through fail; the program declares the capabilities
use irlib.ir

arena mine: i64 slot 0 len 1024   # the program's own arrays need explicit slots (the module's get theirs)

entry fn main() -> i64 {
  ir::read_all()
  var f = 0
  while f < ir::gl_get(ir::G_NFUNC) {
    # ... the pass on function f ...
    f = f + 1
  }
  ir::print_all()
  sys_exit(0)
  return 0
}
```

The module has no `cap`, `entry` or `slot`. Every function of it is called `ir::NAME`; every constant is `ir::NAME`.
Rux limits: at most 4 parameters per function, at most 48 record fields; `&&` and `||` evaluate both sides. The accessors
mask the record number and the field, so each index is in bounds.

## Public functions

Reading and printing

- `read_all() -> i64`: reads the IR from stdin and parses it. Exit status 3 when the input is not IR in the supported format.
- `print_all() -> i64`: prints every function in the plain format and flushes stdout.

Counts and the words of the module

- `gl_get(g) -> i64`, `gl_set(g, v)`: the words `G_*`. `G_NFUNC`, `G_NBLK`, `G_NINST`, `G_NOPS`, `G_NCASE`, `G_NPARAM`,
  `G_NPRED`, `G_NKEY`, `G_NGLOB`, `G_NSTR` are the counts. Read them with `gl_get`, never through the arrays.

Records (record number, then field constant)

- `fn_get(fi, f)`, `fn_set(fi, f, v)`: function `fi`, fields `FN_*` (`FN_BLOCK_BEGIN`, `FN_NBLOCKS`, `FN_NEXT_ID`, ...).
- `blk_get(bi, f)`, `blk_set(bi, f, v)`: block `bi`, fields `BK_*` (`BK_ID`, `BK_INST_BEGIN`, `BK_NINSTS`, `BK_PRED_BEGIN`, ...).
  `bi` is an absolute block index (`fn_block` gives it).
- `inst_get(ii, f)`, `inst_set(ii, f, v)`: instruction `ii`, fields `IN_*` (`IN_ID`, `IN_TY`, `IN_OP`, `IN_OP_BEGIN`,
  `IN_NOPS`, `IN_TARGET0`, `IN_BLK`, `IN_POS`, `IN_DEAD`, ...).
- `op_get(oi, f)`, `op_set(oi, f, v)`: operand `oi`, fields `OP_KIND` (`K_REF` 0 value, `K_NUM` 1 number, `K_NULL` 2),
  `OP_VAL`, `OP_OFF`, `OP_LEN`, `OP_PRED`, `OP_CST`, `OP_DEF`.
- `case_get(ci, f)`: switch case `ci`, fields `CS_LO`, `CS_HI`, `CS_SUCC`.
- `glob_get(gi, f)`: global `gi`, fields `GB_*` (0 when `f` is outside 0..23).
- `param_get(k)`: a parameter slot of a function (`FN_PARAM_BEGIN` gives the first one).
- `pred_get(k)`: a predecessor block id of a block (`BK_PRED_BEGIN` gives the first one).

Walking

- `fn_block(fi, k) -> bi`: the k-th block of function `fi` (`k` from 0 to `FN_NBLOCKS` - 1).
- `blk_inst(bi, pos) -> ii`: the instruction at position `pos` of block `bi` (`pos` from 0 to `BK_NINSTS` - 1).
- The operands of `ii` are `inst_get(ii, IN_OP_BEGIN)` + 0 .. `IN_NOPS` - 1.
- `id_inst(id) -> ii`: the instruction that defines value id `id` (-1 when none).
- `is_live(ii) -> 1` when `IN_DEAD` is 0.

Editing

- `new_id(fi) -> id`: a fresh value id of function `fi` (its `FN_NEXT_ID`, which is advanced).
- `kill_inst(ii)`: removes `ii` from the printed IR by setting `IN_DEAD`; the printer skips it. The record stays.
- `insert_inst(fi, bi, pos, op) -> ii`: inserts an instruction with operation `op` at position `pos` of block `bi`, with a
  fresh id (`IN_ID`). It has no operands and `IN_TY` -1 (no value); set `IN_TY` for a value. The block's instructions
  move to the end of the instruction arena, which keeps every block's run contiguous. Instructions in other blocks keep
  their indices. Operands that name an instruction by index (`OP_DEF`) are not updated.
- `replace_uses(fi, old, nw)`: every operand of kind `K_REF` in function `fi` whose value is `old` now has value `nw`.
  Its `OP_DEF` becomes -1 (unknown); the printer prints `OP_VAL` only.

Limits and what is not kept up to date

- `OP_DEF` is the reader's fact (the defining instruction index). The edits above do not maintain it; a pass that needs it
  after an edit must not read it.
- `kill_inst` does not renumber anything, so a removed instruction still counts in `BK_NINSTS` and in the operands of
  other instructions.
- The arenas of the module are its own. A pass that needs more arrays declares them in its program with explicit slots
  (the module's slots are given by the compiler, from the top down).

## Build a module (builder)

A program can make a module instead of reading one (rux/ccsema/min/min.rux does it). The functions, in order:
`module_begin()`; then for each function `fn_new(name_off, name_len, ret)`, for each block `blk_new(fi)`, for each
instruction `inst_new(fi, bi, op, ty)` followed by its operands `op_add_num(ii, off, len)` or `op_add_ref(ii, id)`; then
`print_all()`. Names and numbers are text in the module's text area: `text_begin()`, `text_put(c)` for each byte, and
`text_len(off)` after the bytes. `TY_I32` is the type `i32`. Rules: one function at a time, one block at a time, the
instructions of a block in order, and each operand added right after its instruction (the functions fail with status 4
otherwise). Parameters are not built yet. The reader (`read_all`) is unchanged.

More builder calls (added for the ccsema lowering):

- `fn_param(fi, ty)`: a parameter of type `ty` (appended to the function's parameter list, up to 32767).
- `inst_imm(ii, v)`: the immediate `v` of instruction `ii` (an `Alloca`'s size, an `Arg`'s index).
- `inst_mem(ii, memty, signed, tbaa)`: the memory form of a load or store: its access type, sign, and tbaa id (`!tN`;
  0 prints no tbaa).
- `inst_callee(ii, off, len)`: the callee name of a `Call` (printed as `@name`).
- `TY_I64 = 4` is the type of an `Alloca` address; `TY_I32 = 3` is the int type.
- `text_begin()`, `text_put(c)`, `text_len(off)`: write a string into the text area (the names and number texts the
  printer reads); `op_add_num` takes its offset from here.

## Files

- `ir.rux`: the module (reader, data layout, printer, accessors, editing functions).
- `irprint.rux`: read then print; the module's own test program.
- `check.sh`: compares `irprint` with `irpass-ref` on the corpus (`rux/ccir/tests`, `rux/ccir-ref/tests`,
  `rux/ccfull/tests`), in the full and the plain format.
- Converted passes that use the module: `rux/ccfn-eliminate_dead_code/eliminate_dead_code.rux`,
  `rux/ccfn-merge_duplicate_phis/merge_duplicate_phis.rux`.
