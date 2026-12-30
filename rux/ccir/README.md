# FTLC IR text reader in Rux

`ccir.rux` reads the textual IR that FTLC prints with `--emit-ir`, stores it in arrays, and prints it back. The output
is compared byte for byte with FTLC's output. It is the foundation for porting the passes of `src/ir`; it does not
port any pass.

The reference is FTLC 0.4.28 (`src/ir/print.cpp`, `src/driver/main.cpp`, `src/ir/ir.h`).

## Getting the IR text from FTLC

`--emit-ir` (option at `src/driver/main.cpp:1089`) runs the normal front end and `IR::optimize` at the selected
optimisation level, then calls `IR::print(mod, stdout)` and returns 0 without writing an object file
(`src/driver/main.cpp:3312`). It works with `-O0`, `-O3` (the default), `-O1`, `-O2`, `-Os`, and so on:

```sh
FTLC_NOCACHE=1 ftlc --emit-ir -O0 prog.c > prog.O0.ir
FTLC_NOCACHE=1 ftlc --emit-ir -O3 prog.c > prog.O3.ir
```

The IR changes with the optimisation level: `-O0` often keeps allocas, `Load.si32!t2` and explicit loops; `-O3`
has phis, vectors (`v128`, `v256`), `Splat`, etc. Both are the same text format.

## The text format (from `src/ir/print.cpp`)

```
module      = function*
function    = "func " name "(" [type (", " type)*] ") -> " type " {\n" block* "}\n\n"
block       = "b" int ":" ["  ; preds" (" b" int)*] "\n" inst*
inst        = "  " [ "%" int ":" type " = " ] op suffix* "\n"
```

Names are printed verbatim (`f.name.c_str()`, and the callee after `Call @`). They can contain C++ punctuation,
templates and (for operator names such as `S::operator int`) spaces.

The type names, in `Ty` order, are `void i8 i16 i32 i64 f64 v2f64 f32 v128 v256 v512`.

The op names, in `Op` order, are the 94 names of `FTL_IR_OPS` in `src/ir/ir.h`: `Const FConst Arg Alloca
GlobalAddr StrAddr Load Store Copy Add Sub Mul SDiv UDiv SRem URem And Or Xor Shl Sar Shr MulHS MulHU Rotl Bswap
Clz Ctz Popcnt Neg Not Eq Ne Slt Sle Sgt Sge Ult Ule Ugt Uge FAdd FSub FMul FDiv FNeg FSqrt FFma FMin FMax FRound
FAbs FCopySign FEq FNe FLt FLe FGt FGe SExt ZExt Trunc SExt8 ZExt8 SExt16 ZExt16 SIToF UIToF FToSI FRound32 FExt
FTrunc Bitcast Select Call Syscall Phi MemCopy Splat VSad VPack VLane VOp VToInt VMem VConst GOp Ovf CallHi Br
CondBr Switch Ret Unreachable`.

After the op name the suffixes come in this exact order:

1. `Load` and `Store` print `.` + optional `s` (only on `Load`) + a type: `.i64`, `.si32`, `.v256`, ...
2. If the TBAA field is non-zero: `!t` + decimal byte (`!t2`).
3. `Call`: ` @` + callee name.
4. `Arg`, `Alloca`, `GlobalAddr`, `StrAddr`, `MemCopy`, `VConst`, `FRound`: ` #` + signed 64-bit decimal immediate.
5. Operands: after the first operand a single space, then `, ` between operands. Each operand is one of:
   - `%` + signed decimal value id;
   - a number token: signed 64-bit decimal (`%lld`), or a double printed with `%.17g` (for example `0.5`, `1`,
     `1.0000000000000001e+300`, `-0`, `inf`, `nan`, `-nan`; the text does not mark whether a number is an integer
     or a float constant);
   - `<null>` (the printer's fallback for a null operand).
   For `Phi`, each operand is wrapped as `[b` + predecessor id + `: ` + operand + `]`.
6. `VOp` and `VMem`: ` [` + lowercase hexadecimal (`%llx`) + `]`.
7. Terminators: `Br`: ` b` + target; `CondBr`: `, b` + true target + `, b` + false target; `Switch`: `, default b` +
   default target, then for each case `, ` + unsigned decimal low + optional `...` + high + `: b` + target; `Ret` and
   `Unreachable` have only their operands.

`Const` and `FConst` instructions are never printed (`src/ir/print.cpp` skips them); constants appear only as
operands. `Switch` cases are printed with `%llu`, so values above 2^63-1 are valid text.

## What `ccir.rux` does

`ccir` reads stdin to the end, parses the whole module into fixed arenas before producing any output, then prints it
from the arrays:

- functions (`FnRec`): name span, parameter type ids, return type id, block range;
- blocks (`BlkRec`): id, predecessor ids, instruction range;
- instructions (`InstRec`): result id/type, op id, memory type and signed flag, TBAA, immediate, callee span,
  operand range, branch targets, switch default/case range;
- operands (`OpRec`): kind (value ref, number token, null), value or number byte span, Phi predecessor;
- switch cases (`CaseRec`): `lo`, `hi`, `succ`.
- type and op name tables are built at start-up from `data d0` (`TYS`, `OPS`).

Values such as result ids, immediates, block ids and hex immediates are parsed and formatted back canonically.
Number operands (including `%.17g` floats) and all names are kept as exact byte spans so that printing is byte exact.

### Supported subset

- All syntax printed by `src/ir/print.cpp` in FTLC 0.4.28, including every op and type name, every suffix above,
  `Switch` ranges, `Phi` predecessor tags, `VOp`/`VMem` hex immediates, `<null>`, signed 64-bit minimum constants,
  and unsigned 64-bit switch values.
- Function and callee names are arbitrary byte strings on a header line; callee names may contain spaces (C++
  `operator int`) and a callee name ends before the space that starts an operand. (A name whose component after a
  space looks like the start of an operand, e.g. a digit, `%`, `-`, `+`, `<`, `inf`, `nan`, cannot be distinguished
  from a following operand; FTLC's C and C++ names do not have that form.)
- `Load`/`Store` signed flag, all 11 memory types, TBAA `!t1`..`!t255`.
- Canonical numbers and names as produced by `printf` in the reference. Numeric operand spelling is preserved;
  ids/immediates/hex are re-printed in canonical form (no leading zeros, lowercase hex).
- Empty input is a valid empty module and prints as zero bytes.

Not supported or not done:

- Reconstructing IR fields that `print.cpp` does not print (flags such as `nsw`/`inbounds`, alignment, `boolean`,
  block hints, switch weights, function attributes, debug info, source locations, symbol tables). The text does not
  contain them.
- Semantic verification of the IR (SSA dominance, id uniqueness, operand arity, type checking, successor/pred
  agreement, switch target bounds). `ccir` checks the text grammar, not IR validity.
- `Const`/`FConst` as instruction lines (the reference printer never emits them), uppercase hex digits, and
  non-canonical textual variants. Malformed or unsupported input ends with status 3 and writes nothing.
- A number token that is not a decimal integer/float spelling accepted by the parser (for example a bare `+`,
  missing exponent digits, or a hexadecimal float) ends with status 3.

### Limits and status

Fixed arenas, checked before use; overflow ends with status 4:

| Storage | Limit |
|---|---:|
| input text | 8323072 bytes (8 MiB minus 64 KiB read chunk) |
| functions | 4096 |
| blocks | 32768 |
| instructions | 131072 |
| operands | 262144 |
| switch cases | 65536 |
| parameters | 32768 |
| predecessors | 131072 |

Output is streamed and flushed whenever its 1 MiB buffer is nearly full, so it has no total length limit.

Exit status: `0` success; `3` unsupported or malformed IR text (no output written); `4` an arena or input limit was
exceeded; `1` a read or write error.

## Build and test

```sh
export RUL_LANG=/path/to/rul-lang
"$RUL_LANG"/rux/build/ruxc rux/ccir/ccir.rux /tmp/ccir
sh rux/ccir/check.sh                 # stored reference IR + syntax/reject tests
sh rux/ccir/check.sh /path/to/ftlc   # also compiles every test source with the live reference
```

`tests/` has 41 small C/C++ programs (`*.c`, `*.cpp`) with the reference IR at `-O0` and `-O3` in `*.O0.ir` and
`*.O3.ir` (82 files), plus `tests/syntax/` for forms not otherwise reached by the small C corpus (`Switch`, `VOp`,
`VMem`, all op names, extreme numbers, `<null>`, names with templates/operators) and `tests/bad/` for inputs that
must end with status 3. `check.sh` compares every stored IR file, checks the reject status and empty stdout, and with
an FTLC path also compares `ccir` against freshly produced reference IR byte for byte.

Last measured with FTLC 0.4.28:
`88 stored same (385710 bytes), 6 rejected, 82 live reference same (382046 bytes), 0 different`.
