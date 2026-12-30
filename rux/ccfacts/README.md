# facts: the optimizer's decision record, written as JSON

`facts.rux` is `src/driver/facts.cpp` of FTLC 0.4.28 as a standalone program. FTLC writes this file with
`--facts=FILE`: for each function the optimizer touched it lists what was inlined, what was refused and why, which
calls were left, which loops were vectorized and why not, and which effects (may throw, allocates, syscall) each
function has, directly or through its callees.

The port does not run the optimizer. It takes the record the optimizer's hooks leave behind and writes the same
JSON that FTLC writes. So the input is a text file of those records, and the output is byte for byte what
`write()` in `facts.cpp` writes for the same records.

```
facts < INPUT > OUTPUT          (status 0: written; 3: the input is unsupported or malformed; 4: a capacity is full)
```

## What the port computes, and what it takes as given

Computed by the port (the code of `facts.cpp`): the direct effect witnesses of each function (`optimized()`, from its
body events, in order), the call list and the reason of each call, the refusal lookup (the last refusal recorded for a
callee at a line wins), the reason texts of `fallback_reason()` and of the size refusals (`not_inlined` with a
`SizeRefusal`), `never_returns()`, the effect propagation over the call graph (`write()`), the shown names
(`append_shown_name`), the locations (`put_at`), and the JSON layout.

Taken as given, because they are measurements of the optimizer that the writer does not make: the IR sizes
(`ir_before`, `ir_after`), the codegen numbers (`code_bytes`, `frame_bytes`, `spill_slots`), and the loop records
(which loops exist, how they were vectorized or why not, and the refusals of each loop). The program writes them as
they are given.

## Input format

Text, ASCII only, LF line ends, no empty lines, no comment lines. Each line is fields separated by TAB; a field is
the text up to the next TAB, so a name or a reason may contain spaces but not TAB, LF or any byte of 0x80 or more.
Numbers are decimal, with an optional leading `-`. A `-` in a field means "none" where the line says so.

The first line is the header and the `opt`, `exc` and `src` lines are required, each exactly once.

| Line | Fields | Meaning |
|---|---|---|
| `ftlc-facts-in	1` | | the format version (the first line) |
| `opt	L` | level | the optimization level written as `"opt"` (FTLC's `opt_level`); 0 is -O0, which changes the reasons |
| `exc	F` | flag | the module's exception flag: the index of the global `m.exc_flag`, or `-1` when there is none |
| `src	FILE	N` | file, lines | the source file the locations name; lines 1 to N have a location, other lines have none |
| `func	I	NAME	DECL	FLAGS	ALLOC	IRB` | | function number I (0, 1, ... in order), see below |
| `rec	I	IRA	CODE	FRAME	SPILLS` | | function I is optimized (written to the output); its IR size after optimization and its codegen numbers |
| `inl	I	LINE	C` | | the optimizer inlined callee C (a function number) at LINE into I |
| `ref	I	LINE	C	WHY` | | the optimizer refused to inline C at LINE into I, for the reason WHY |
| `sref	I	LINE	C	CSIZE	CALLER	CAP	LIMIT	COLD	FLAGS` | | refused by size: the numbers of `SizeRefusal`; FLAGS is a list of `recursive`, `cold_site`, `in_loop` or `-` |
| `call	I	LINE	C	UNREACH` | | a call left in I at LINE to C (`-` is an indirect call); UNREACH is 1 when `__builtin_unreachable` follows it |
| `fresh	I	LINE` | | an inlined allocation in I at LINE |
| `store	I	LINE	G` | | a store of 1 to global number G in I at LINE (a throw when G is the exception flag) |
| `sys	I	LINE	N` | | a system call in I at LINE with number N, or `-` when the number is not a constant |
| `loop	I	LINE	HOW	WHY` | | a loop of I at LINE: HOW is the vectorizer's name for it, or `-`; with `-`, WHY is the reason it was not vectorized |
| `lref	I	BY	WHY	OP	LINE` | | a refusal of the last loop of I: BY is the vectorizer, OP the operation or `-` |

FLAGS of a `func` line: a list of `noinline`, `noreturn`, `setjmp`, `always_inline`, `keeps_exc_flag`, `fnptr_table`
(the function is a function-pointer dispatcher), `fnptr_thunk`, `undefined` (no definition in the program), `runtime`
(a runtime function), separated by commas, or `-`. ALLOC is the allocator (-1 is none, 1 and more allocate). IRB is the
IR size before optimization, or `-` when it was not measured.

Rules the input must keep (the port and the reference both refuse an input that breaks one, with status 3 and 2):

- the header is the first line and `opt`, `exc` and `src` appear exactly once each;
- the `func` lines are numbered 0, 1, ... in order (they may come anywhere among the other lines, since all of them are
  read first); names are unique and not empty; a `rec` appears at most once per function;
- every function or callee number is in range; `call` UNREACH is 0 or 1, and a `call` with UNREACH 1 is the last body
  line of its function (body lines are `call`, `fresh`, `store`, `sys`);
- a function that is not optimized (no `rec`) may have hook lines and body lines, which are read but not written;
- `lref` follows a `loop` line of the same function, and a vectorized `loop` (HOW not `-`) has WHY `-`;
- flags are the words listed above and nothing else; numbers are decimal (negative only where the table says so).

The records the port takes from the lines are the ones `facts.cpp` keeps: the `inlined` list in input order, the
refusals (the last one for a callee and line wins, and `sref` texts are the reasons `not_inlined` makes), the `calls`
in input order, and the `loops` and their refusals in input order.

## Output

The JSON that `write()` writes, byte for byte: one object per optimized function, in function order, with name, shown
name, location, IR and codegen numbers, `inlined`, `calls` (with the reason of each), `loops`, and the effects
`may_throw`, `allocates`, `syscall`. The examples are in `tests/`.

## Checks

`check.sh` runs every `tests/NAME.in` through the port and compares with `tests/NAME.expected`, which is what the
reference writes (`ref/facts_ref.cpp`, FTLC's own `facts.cpp`, unmodified, with the records set up from the input).
With `REF=path/to/facts_ref` the reference is also run and must still give the expected files. The malformed inputs
in `tests/bad/` must each be rejected with status 3 by the port.

## Limits

An input beyond these arena limits ends with status 4 (not a guess): 256 functions, 8192 events (the body lines and the
hook records together), 1024 loops, 1024 loop refusals, 786432 bytes of input. A line with more than 16 fields is
malformed (status 3, as no line of the format has that many). The reference has no such limits.
