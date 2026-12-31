# The input of ccdwarf

A text file with one record per line. Every line ends with LF. The fields of a line are separated by one TAB. The
first field is the name of the record. The first line is `ftlc-dwarf-in`, TAB, `1`.

`ref/dwarf_ref.cpp` reads the same format (`run_records`) and writes it from a real compile (`dump_records`). Both
readers refuse a file that breaks a rule of this page, with status 2.

## Fields

- A number is decimal: an optional `-`, then 1 to 18 digits. The ranges are `u32` (0 to 4294967295), `i32`, `u8`,
  `i16`, `flag` (0 or 1), `addr` (0 or more) and `any` (every number of 18 digits). `frame` is -1073741824 to
  1073741824: FTLC adds such numbers in 32 bits, so the format keeps the sums inside.
- `type` is the number of a `type` line (the first one is 0, and it may come later in the file), or -1 for none.
- `text` is a name. `\\`, `\t`, `\n` and `\0` stand for a backslash, a TAB, an LF and a byte 0. Every other byte is
  itself, except 0. A text may be empty.
- `path` is a `text` without `\0` (FTLC has these as C strings).

## Records

| Record | Fields | In FTLC |
|---|---|---|
| `img` | TEXT `addr`, CODE_SIZE `addr`, CXX `flag` | the `text` argument, `LinkImage::code_size`, `LinkImage::cxx`; required, once |
| `cwd` | DIR `path`, at most 4095 bytes | `current_dir()`; required, once; empty when it fails |
| `input` | FILE `path` | `LinkImage::input`; at most once; without the line it is null |
| `file` | FILE `path` | `set_diag_file`; at most once; without the line it is `<input>` |
| `map` | FIRST `u32`, LINE `u32`, FILE `path` | a `LineMapEntry`: the expanded lines from FIRST on are FILE from LINE on |
| `mark` | FROM `u32`, DELTA `any`, FILE `path` | a `LineMark` (a `#line`); an empty FILE keeps the name |
| `foreign` | LINE `u32`, FILE `path` | a line of a plugin's file (`diag_foreign_file`), number 0xF0000000 and up |
| `type` | KIND 0 to 6, ENCODING `u8`, SIZE `u32`, ELEM `type`, COUNT `any`, LIB_STRING `flag`, NAME `text` | an `IR::DebugType`; the kinds are base, pointer, reference, struct, union, array, opaque |
| `mem` | TYPE `type`, OFFSET `u32`, BIT_WIDTH `u8`, BIT_OFFSET `u8`, BASE `flag`, NAME `text` | a member of the last `type` line |
| `fn` | START `u32`, ENTRY `u32`, END `u32`, HAS_CFI `flag`, OUTERMOST `flag`, DECL_LINE `u32`, INTERNAL `flag`, NAME `text` | a `FuncDebug` and its `IR::Function`; with 5 fields only, `func` is null |
| `ln` | POS `u32`, LINE `u32` | an entry of `lines`, with the expanded line (`body_line_flag` included) |
| `cf` | AT `u32`, CFA_OFF `i32`, CFA_REG `u8`, SAVED `u8` | a `CfiRow` |
| `sv` | REG `u8`, OFFSET `i16` | an entry of `saves` |
| `vo` | OFFSET `frame`, or `-` for `no_var_off` | an entry of `var_off` |
| `var` | TYPE `type`, ROUND `frame`, AT `i32`, PARAM `flag`, INDIRECT `flag`, SLOT `flag`, NAME `text` | an `IR::DebugVar`; SLOT is 1 when its slot is not null |
| `glob` | ADDRESS `addr` or `-`, NAME `text` | a global of the module and its entry of `glob_addr` (`-`: it has none) |
| `dbg` | GLOBAL, TYPE `type` | an entry of `debug_globals`; GLOBAL is the number of a `glob` line |

## Order

- The records may come in any order, apart from the rules below. The order inside one kind of record is kept.
- `mem` belongs to the last `type` line before it. `ln`, `cf`, `sv`, `vo` and `var` belong to the last `fn` line before
  them. Without such a line they are an error.
- A `fn` line of 5 fields takes no `ln` and no `var` (FTLC would read a null pointer).
- The FIRST of the `map` lines and the FROM of the `mark` lines do not get smaller (FTLC searches these tables by
  halving them).
- After a `glob` line with `-`, every other `glob` line has `-` (`glob_addr` is a list that ends early).

## Example

```
ftlc-dwarf-in	1
img	4194592	59	0
input	b.c
cwd	/work
file	b.c
map	1	1	b.c
type	0	5	4	-1	0	0	int
fn	0	0	59	1	0	3	0	main
ln	0	3
cf	0	8	7	0
cf	1	16	7	1
sv	6	-16
vo	-24
var	0	0	0	0	0	1	x
```
