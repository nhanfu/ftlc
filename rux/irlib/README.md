# irlib: the FTLC IR module for Rux passes

`irlib.ir` (file `rux/irlib/ir.rux`) reads FTLC's IR text, keeps it in arrays, and prints it back in the plain format
(FTLC's `IR::print`, as `rux/ccir` prints it). A pass is a program that uses the module: it reads the IR, changes it
with the functions below, and prints it. Its own code is only the pass.

The reader, the data layout and the printer are those of `rux/ccfull/ccfull.rux`. The full IR format
(`IRREF_FULL=1 irpass-ref PASS FILE.c --before`) and the plain one are both read.

A block is named by its position in its function. Text whose labels leave numbers out (`b33` then `b37`, as
straight from lowering) is numbered by position as it is read, in the preds, the phis and the branches, so such a
function prints with other labels than it came with.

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
  their indices. Operands that name an instruction by index (`OP_DEF`) are not updated. Each call copies the block, so
  many instructions at one place go through `open_slots` instead.
- `open_slots(bi, pos, count)`, then `take_slot(fi, op) -> ii` up to `count` times: the same result as `count` calls of
  `insert_inst` at `pos` (the later take stands first), with the block copied once. Take them all before printing.
- `replace_uses(fi, old, nw)`: every operand of kind `K_REF` in function `fi` whose value is `old` now has value `nw`.
  Its `OP_DEF` becomes -1 (unknown); the printer prints `OP_VAL` only.

Limits and what is not kept up to date

- `OP_DEF` is the reader's fact (the defining instruction index). The edits above do not maintain it; a pass that needs it
  after an edit must not read it.
- `kill_inst` does not renumber anything, so a removed instruction still counts in `BK_NINSTS` and in the operands of
  other instructions.
- The arenas of the module are its own. A pass that needs more arrays declares them in its program with explicit slots
  (the module's slots are given by the compiler, from the top down).

- `print_all_consts()`: `print_all` plus the `Const`/`FConst` lines and `value@%id` operands (full-format input). It is
  the reference's full format without module lines and key groups, so a pass that only moves or merges constants
  (`canonicalize_constants`) can be compared:
  `IRREF_FULL=1 irpass-ref PASS F.c --after | sed -e '/^;/d' -e 's/  ; [a-z_]*=.*$//'`.
- `key_get(ki, f)`: field `f` (`KY_*`) of key record `ki` (the full format's `key=value` pairs).
- `pred_set(k, v)`, `case_set(ci, f, v)`: write a predecessor entry, a switch case.

`id_inst` answers -1 after `read_all` (the reader clears its table after each function). Use `values::build_defs` and
`values::def`.

## irlib.values: definitions, uses, numbers, replacement, addresses

`use irlib.values`. One function at a time.

- `build_defs(fi)`, then `def(id) -> ii`, `op_def_inst(oi) -> ii` (-1 none). Call again after instructions move.
- `count_uses(fi)`, then `uses(id)`: uses by live instructions.
- Number operands: `is_int(oi)`, `is_small(oi)` (at most 15 digits), `int_of(oi)`, `op_add_int(ii, v)` (the operand of
  the newest instruction), `num_text(v)`, `op_assign(dst, src)` (copy an operand record, keeping the phi predecessor).
- FTLC's `Replacer`: `rep_reset()`, `rep_set(id, oi)` (uses of `id` will read what `oi` reads), `rep_resolve(oi)`,
  `rep_apply(fi)`.
- `base_offset(oi) -> oi` and `base_off()`: FTLC's `base_offset` (i64 `Add` by constants).
- `writes_unknown_memory(ii)`: FTLC's; with plain input every `Call` answers 1. `tbaa_disjoint(a, b)`.

## irlib.cfg: successors, reverse postorder, dominators, loops

`use irlib.cfg`. Blocks are named by position `k` (= `BK_ID`). Results are for the function asked last and are not
updated by edits.

- `terminator(fi, k) -> ii`; `succs(fi, k) -> n` and `succ_at(i)` (CondBr: true, false; Switch: default, then each
  other target once).
- `rpo(fi) -> n`, `rpo_at(i)`, `rpo_of(k)` (-1 unreachable): FTLC's order without profile weights.
- `dominators(fi)`, `idom(k)`, `dom_pre(k)`, `dom_post(k)`, `dominates(a, b)`.
- `loop_depths(fi)`, `loop_depth(k)`; `back_edge(p, h)`, `loop_mark(fi, h) -> size` then `in_loop(k)`.

## irlib.edit: blocks, instruction runs, predecessors and phis

`use irlib.edit`. Positions stay valid across `new_block`; absolute block indices do not.

- Rewrite a block: `run_begin()`, then `run_copy(ii)` or `run_new(fi, op, ty)` (+ operands) for each instruction in
  order, then `run_end(fi, k)`. Covers insert, erase, move and split. `compact(fi, k)` drops killed instructions.
- Operands: `ops_begin(ii)`, then `ir::op_add_ref`, `ir::op_add_num`, `values::op_add_int` or `op_add_copy(ii, oi)`.
- `pred_index(fi, k, p)`, `preds_begin(fi, k)`, `pred_push(fi, k, p)`, `erase_operand(ii, m)`,
  `remove_pred(fi, k, p)` (with phi operands), `replace_pred(fi, k, pair(old, nw))`, `retarget(fi, k, pair(old, nw))`.
- `new_block(fi) -> k`, `add_br(fi, k, t)`, `split_edge(fi, b, i)` (the i-th successor).
- `order_begin(fi)`, `order_put(k)`..., `order_end(fi)`: reorder and drop blocks. `remove_unreachable(fi)`.

## irlib.calls: callees and ABI facts

`use irlib.calls`. The facts need full-format input.

- `find_fn(off, len) -> fi`, `callee(ii) -> fi`.
- `attrs`, `reg_ret`, `byval_plan`, `sret_size`, `keeps_exc_flag`, `exc_always`, `is_runtime` (of `fi`).
- `callee_writes_other(ii)`, `callee_writes_params(ii)`.
- `npieces(fi, kind)`, `piece(fi, kind * 65536 + p, field)`: `ret_pieces` (kind 0; fields offset, mem type, sign) and
  `arg_pieces` (kind 1; fields param, align, offset, mem type, sign).

## irlib.alias: classes, escapes, offsets, strides, roots (AliasInfo, pieces 1 and 2)

`use irlib.alias`. Port of FTLC's `AliasInfo` (`src/ir/alias.cpp`). Full-format input (`IRREF_FULL=1`): a constant operand
`c@%id` names its Const instruction.

- `analyze(fi) -> sweeps`: the classes of function fi, run to a fixed point. Call it once per function before the queries.
- `class_of_id(id)` (0 is the unknown class), `escapes(c)`, `addressable(c)` (escapes by the rest of the program), `is_local(c)`
  (an alloca), `is_result(c)` (the sret result), `num_classes()`.
- `offset_of_id(id)` (the i64 minimum when unknown or strided), `stride_of_id(id)` (0 when none), `stride_base_id(id)`.
- `roots_of_id(id)` (the roots mask; 1 when none), `disjoint_roots_id(a, b)`, `disjoint_id(a, b)`, `arg_based_id(id)`, `class_bit(c)`.
  The roots and the argument-based values are computed on first use (`ensure_roots`) from the last `analyze`.

Ported: the classes of fresh values, allocas, allocator calls, arguments (sret result, restrict parameters), globals
(GlobalAddr: one class per global, hidden when `taken=0`; StrAddr), Sub and And of an alloca mask, Add with a constant or a
scaled index (offset and stride), loads and stores (the class stride), phis (the class joined by all operands, withdrawn
when the classes differ), pointer differences (int_addr Sub), the escape step of each use (Load/Store address, MemCopy,
Add/Sub/And, Call through `no_capture` or memset), and the phi escapes.

Ported in piece 2: the roots (`roots_of_id`, the vec buffer bit, `class_bit`) and the argument-based addresses (`arg_based_id`), with
`disjoint_roots_id` and `disjoint_id`.

Not ported yet (the rest of alias.cpp): `buffer_owner`, `owner_disjoint`, `for_each_passed_class`; `compute_no_capture`
(the module pass that sets `no_capture`; the queries here read the printed `no_capture` only); `compute_write_summaries`;
`MemoryWrites` (`add`, `add_one`, `clobbers_load`) and `shared_index_form`.

Test: `aliasdump` (`rux/irlib/aliasdump.rux`) prints the facts of each value (the last two columns are the roots and argb). `check.sh` compares it on `tests/alias_facts.c`
at two stages (`lvn --before`, where `taken=?`; `fold_unwritten_globals --after`, where `taken` is known) with
`tests/alias_facts.lvn.facts` and `tests/alias_facts.fold.facts`. Those expectations were checked by hand against the rules
in alias.cpp; no FTLC tool prints alias facts, so they are not generated by FTLC.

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
- `values.rux`, `cfg.rux`, `edit.rux`, `calls.rux`, `alias.rux`: the modules above. `aliasdump.rux`: the alias test program.
- `irprint.rux`: read then print; the module's own test program. `cfgdump.rux`, `editcheck.rux`, `constprint.rux`: tests of the others.
- `check.sh`: compares `irprint` with `irpass-ref` on the corpus (`rux/ccir/tests`, `rux/ccir-ref/tests`,
  `rux/ccfull/tests`), in the full and the plain format.
- Converted passes that use the module: `rux/ccfn-eliminate_dead_code/eliminate_dead_code.rux`,
  `rux/ccfn-merge_duplicate_phis/merge_duplicate_phis.rux`.
