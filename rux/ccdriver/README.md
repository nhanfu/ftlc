# ccdriver: compile and link C programs through the Rux pipeline

`ftlc-rux.sh` is a C compiler driver for the Rux parts:

```
C sources -> rux/pp -> fixups -> rux/ccdriver/meta.rux (data model)
          -> rux/ccsema/lower/lower.rux -> (-O1: IR passes, inline.rux) -> rux/ccdriver/va.rux
          -> rux/ccemit -> rux/ccasm -> rux/ccelf
```

Several `.c` files are compiled to separate objects and linked into one
program. `-c` produces a `.o` per source, `-S` produces assembly, `-E` runs only
the preprocessor, and `.o`, `.s` and `.a` inputs are accepted when linking.
No host C/C++ compiler is invoked. Assembly and linking use the Rux programs
`rux/ccasm` and `rux/ccelf`; `sed` and `awk` are still used for the small
source/IR fixups described below. For comparison, setting `FTLC_RUX_AS_LD=1`
makes the driver assemble and link with the host `as` and `ld` instead (and
uses a separate cached `start.as.o` object).

## Usage

From the repository root:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-e2e \
rux/ccdriver/ftlc-rux.sh [options] FILE...
```

Supported options:

- `-o FILE`: output path (a program name for linking, `.o` for `-c`, `.s` for
  `-S`, preprocessed text for `-E`; output files default to `a.out`, or the
  input basename with `.o`/`.s`). With `-c`/`-S`/`-E` and several inputs the
  outputs are written beside the current directory and `-o` is refused.
- `-c`: compile `.c` sources to `.o` objects without linking; `.s` files are
  assembled and `.o`/`.a` inputs are copied.
- `-S`: compile `.c` sources to `.s` assembly without assembling or linking.
- `-E`: preprocess only, to standard output unless `-o` is given.
- `-I DIR` / `-IDIR`: add an include directory (the source file's directory
  and `rux/ccast/inc` still come first, before the system directories).
- `-D NAME[=VALUE]` / `-DNAME[=VALUE]`: define a preprocessor macro.
- `-U NAME` / `-UNAME`: undefine a preprocessor macro.
- `-O0` (default), `-O1`, `-O2`, `-O3`: `-O0` uses the plain lowering with no
  passes; `-O1` and above run the ported IR passes listed below and `ccemit
  --regalloc`.
- `-l NAME` / `-lNAME` and `-L DIR` / `-LDIR`: add link libraries and search
  directories before the default `-lc -lm`.

Exit status is 0 on success; otherwise the failing stage's status is returned
(for example 3 when the lowering, `ccemit`, `ccasm` or `ccelf` refuses the
input, 2 for a bad command line). The preprocessor, lowering and emitter are
built in separate per-object jobs of the same translation unit, so `-c`
objects can be linked later by another driver invocation. `-L DIR`/`-LDIR`,
`-lNAME` and the default `-lc -lm` are passed to `ccelf`, which links libc and
libm dynamically and accepts `-L` directories (archives are not read).

## Build caching

The script builds `pp`, `lower`, `ccemit`, `meta`, `pf`, `va`, `ccasm` and
`ccelf`, plus (at `-O1` and above) every pass program `p_<dir>` from the
`opt_passes` list, with
`$RUL_LANG/rux/build/ruxc --lib=<root>/rux` when the binary is missing or older
than its own `.rux` source or any `.rux` source of the module it uses. All
missing or stale programs needed by an invocation are collected first and
built in parallel with `xargs -P`, using the number of online CPUs by default
(`FTLC_RUX_JOBS` overrides the job count). A failing compiler build prints the
error and the program name and makes the driver exit 2. Binaries and `start.o`
are put in `${FTLC_RUX_BUILD:-$TMPDIR/ftlc-rux-build}`. With
`FTLC_RUX_AS_LD=1`, `start.o` comes from host `as` and is cached as
`start.as.o`, while the default `start.o` is a `ccasm` text object.

On this 12-CPU machine, building all 57 stage programs from scratch with 12
jobs takes 2.6 s (2.6-2.9 s measured for a full clean `-O1` compile of a
one-line program), versus about 14.8 s with one job.

## Optimisation passes at `-O1`

The pass list is in `ftlc-rux.sh` (`opt_passes`), in the order the FTLC
pipeline runs them. Each pass is a separate Rux program provided by its
`rux/ccfn-*` or `rux/ccir-*` directory:

```
ccir-mem2reg ccfn-simplify_cfg ccfn-fold_constant_branches ccir-branches
ccfn-fold_known_compares ccfn-eliminate_dead_code ccir-tailrec
ccfn-widen_counted_extensions ccfn-combine_byte_loads ccfn-combine_byte_stores
ccfn-widen_sign_extensions ccfn-fold_known_compares ccfn-eliminate_dead_code
ccfn-eliminate_dead_stores ccfn-combine_byte_loads ccfn-reassociate_by_height
ccir-extend ccfn-eliminate_dead_code ccfn-sink_single_uses
```

The list keeps the FTLC pipeline order but drops the passes that either exit
with status 3 on the plain lowering metadata (many need full-format facts) or
did not change the IR of the real corpus and benchmarks. This trim cut the
`-O1` multi-file project compile time roughly in half with essentially the
same generated code on the benchmarks; the remaining pass count is 19
entries instead of 60.

After the pass chain, `rux/ccdriver/inline.rux` (built with `irlib.ir`)
inlines calls to small pure single-block functions defined in the module:
at most 16 arithmetic/conversion instructions with no loads, stores, calls or
control flow, with parameters substituted at the call operands.  It removes
the per-call overhead of helper functions such as `sha256`'s `ror32`.  After
inlining it folds integer instructions whose operands are both small numeric
constants, so a constant shift count reaches ccemit as an immediate shift.

Passes whose program reads the plain lowering text get the current IR
directly. Passes that use `irlib.ir` or the full-format reader get the
`meta.rux` metadata lines prepended again (the pass output itself is plain
format, so the metadata is re-prepended for each such pass). A pass that exits
non-zero (its documented unsupported input shape) is skipped and the IR is
left as it was; if `ccemit` rejects the final optimised IR, the driver retries
without the passes so compilation still succeeds with the `-O0` IR.
`ccfn-hoist_loop_invariants` is omitted from the list: it expects the
full-format memory, alias and callee-attribute facts, and given the plain
lowering plus `meta.rux` it treats calls and loads as invariant and hoists
them out of loops (`PASS-BUGS.md`). `ccfn-fold_unwritten_globals` is also
omitted: at `-O1` it miscompiled `64_stdio`, `71_varargs_libc`, `interp` and
`project_multi` (wrong exit status or output; see `PASS-BUGS.md`).

### Backend note

- `ccir-mem2reg` uses `promote_allocas` and may introduce `Phi` values.
  `ccemit --regalloc` lowers them with predecessor-edge copies and
  phi-aware register liveness.

`ccir-ref` is a reference harness directory, not an IR pass program.

## Supported input

- `#define` object and function-like macros.
- `#include "local.h"` (the directory of the source file is also passed as
  `-I` so angle includes of local headers work), and standard system headers
  (`stdio.h`, `stdlib.h`, `string.h`, `stdint.h`, `stdbool.h`, `ctype.h`,
  `math.h`): the driver runs `pp` with `rux/ccast/inc/predef-c.txt` and
  `-D_DEFAULT_SOURCE=1` (before user `-D`/`-U` options, matching the POSIX and
  misc declarations FTLC's headers expose) with `rux/ccast/inc` before the two
  x86-64 Linux system include directories, and links with `-lc -lm`.
- The C subset implemented by `rux/ccsema/lower` (arithmetic including
  `float`/`double`, locals, control flow, functions, pointers/arrays,
  enums/typedef/const/volatile, structs/unions when the lowering provides
  them). More than six integer arguments are passed on the stack.
- Global variables, static locals, initializer data, relocations and string
  literals: `meta.rux` parses the preprocessed unit with `rux/ccast` and writes
  the full-format `; global`, `; data`, `; reloc` and `; string` metadata lines
  matching the lowering's global indices (`GLOB_BASE`) and string ordinals
  (`STR_BASE`). `ccemit` turns the referenced ones into data/rodata sections.
- Calls to C library functions, in particular `putchar`, `abs`, `exit` and
  `printf`. External `extern` globals such as `stdin`/`stdout`/`stderr` are
  left as undefined references for the dynamic linker instead of being emitted
  as zeroed local `.bss` objects. External function declarations with
  floating-point parameters also provide argument-type metadata for literal
  arguments in the plain IR. Linking is dynamic:

  ```sh
  $BUILD/ccelf -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o OUT start.o unit.o -lc -lm
  ```

  `FTLC_RUX_AS_LD=1` replaces that step (and `ccasm`) with host
  `as`/`ld` for comparison.

  `rux/ccemit/start.s` calls C library `exit` with `main`'s result so buffered
  stdout is flushed before the process ends. `ccemit` permits direct calls to
  symbols that are not defined in the IR module; the linker resolves them.
  `printf` is rewritten by `pf.rux` to fixed-signature helper calls with
  prototype declarations chosen from its format string; after lowering, the
  helper calls are renamed back to `@printf`, `ccemit` types the arguments
  from the literal format (so integer-valued floating constants are still
  passed in `xmm` registers), and the linker resolves libc `printf`.
  Calls to the other variadic libc functions (`fprintf`, `sprintf`,
  `snprintf`, `scanf`, `fscanf`, `sscanf`, `open`, ...) keep FTLC's packed
  argument array in the lowered IR; `va.rux` rewrites each one to standard
  System V arguments by loading the packed slots (using the store type to
  choose integer/pointer versus `double`) and appending them to the call.
  User-defined variadic functions are left on FTLC's packed convention, which
  their lowered definition expects.

## Multi-file lowering and symbol visibility

`rux/ccsema/lower` requires a `main` definition and only lowers the functions
reachable from it (see `LOWER-BUGS.md`). To compile ordinary translation
units, and to emit every function defined in a unit even when `main` does not
call it, the driver:

1. preprocesses with `-Dmain=__rux_user_main`;
2. asks `meta.rux` for the list of defined functions (with parameter counts
   and static flags) in the `fndef=` tokens on the `; module` line;
3. prepends old-style declarations `int name();` and a synthetic `main` that
   calls every defined function with no arguments, lowers the unit, removes the
   synthetic `main` function from the IR, and renames `__rux_user_main` back to
   `main`.

Old-style declarations let the synthetic calls reach functions of any
signature (including struct-by-value parameters) while the lowered definitions
keep their real signatures. The synthetic `main` never reaches `ccemit`.

Static file-scope variables, static locals and static functions are emitted as
local symbols (no `.globl`) by `ccemit`, so two translation units may both use
a static name such as `hidden` or `helper` without a link collision. Metadata
carries the static flag in the global `local=` field and in `fsig=<hex>:z`
tokens for static functions. Defined globals are emitted even when no function
in their own unit references them, so an `extern` declaration in another unit
links; `extern` declarations with no definition are still left undefined.

## Driver-side fixups for neighboring modules

The compiler now accepts prototypes, `void` functions and calls to external
functions directly, so the driver no longer prepends temporary stub
definitions, rewrites `void exit`, strips the `printf` declaration, or filters
stub functions out of the IR. A few small fixups remain because the modules it
drives do not handle these shapes yet:

1. `rux/pp` emits `# line "file"` markers and `rux/ccast`'s lexer does not
   accept lines beginning with `#`; the driver strips those lines.
   The driver's own parser for metadata accepts a bare `return;` in void
   functions, and `pf.rux` reads all adjacent string literals of a `printf`
   format so split formats such as `"%.2f " "%d"` receive the right stub
   parameter types.
2. `rux/ccast`/`rux/ccsema` represent variadic calls with a hidden packed
   argument array rather than the C ABI, and `rux/ccsema` does not expand
   `printf`. `pf.rux` therefore rewrites each literal-format `printf` call to
   a numbered helper name and adds a matching fixed-signature prototype (no
   function body). Calls are renamed to `@printf` after lowering; `ccemit`
   uses the format string to recover the argument types for the ABI.
   `va.rux` handles every other variadic libc call from the lowered packed
   array before `ccemit`, and leaves user-defined variadic functions packed.
3. The plain lowering text carries globals and strings through side-channel
   `; global`, `; data`, `; reloc` and `; string` lines emitted by `meta.rux`.
   `meta.rux` also puts a `fnid=<id>:<hex name>:<hex key>` token on the
   `; module` line for each address-taken function so `ccemit` can synthesize
   the `__ftl_fnptr_call<...>` dispatch that `rux/ccsema` names in calls but
   does not emit as a function definition.

Known failures that belong to the untouched neighboring modules are recorded
in `LOWER-BUGS.md`.

## Tests

`check.sh` compiles every `tests/*.c` at `-O0`, `-O1` and `-O2` with
`ftlc-rux.sh` and with the FTLC reference binary (`FTLC_NOCACHE=1
/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2`), compares
exit status and stdout, and then does the same for each project directory under
`tests/*/` (all its `.c` files and optional `inc/` headers). For a project it
also checks the separate `-c` object build and link, the `-S` assembly build and
link, and that `-E` expands the local header. It prints `ccdriver: N passed, M
failed` as the last line and exits 1 on any failure. The driver uses `ccasm`
and `ccelf`, so `as` and `ld` need not be installed; `FTLC_RUX_AS_LD=1` is the
comparison path. Faults found and fixed in `ccasm`/`ccelf` during this
integration are recorded in `ELF-BUGS.md`.

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-e2e \
sh rux/ccdriver/check.sh
```

The 94 single-file programs plus the five multi-file projects under `tests/`
(99 programs x 3 optimisation levels = 297 checks) cover return values,
`#define`, local `#include` (macros and a header function), arithmetic,
branches, loops, calls/recursion, pointers, switch, integer widths,
`putchar`/`abs`/`exit` (including a `void exit` declaration), globals, static
locals, string literals, `float`/`double`, more than six arguments,
initializers and `printf` (including a floating-point argument, which exercises
`%al`), plus 32 programs that print with `printf` over structs, unions,
bit-fields, nested and designated initializers, arrays, pointers and pointer
chains, function pointers, floating-point arrays and mixed arguments, globals
and relocations, volatile locals, and large unsigned conversions; the last
nine include larger programs for function-pointer tables and struct members,
16 mixed parameters, 64-bit-wide mixed-function-pointer calls, struct return
and parameter passing, switch fallthrough, constant-folded integer and
floating conversions, negative zero, string relocations with addends, and
float-containing structs; the last seven include and exercise the system
headers `stdio.h`, `stdlib.h`, `string.h`, `stdint.h`, `stdbool.h`, `ctype.h`
and `math.h` (including libc globals and `-lm`); the last two exercise
variadic libc calls (`fprintf`, `sprintf`, `snprintf`, `scanf`, `fscanf`,
`sscanf`) and a user-defined variadic function with `int`, `long`, `double`,
`char *` and more than six arguments; the last three exercise a `const int`
array bound, `argc`/`argv` startup values, and function-pointer dispatch with
a prefix-named function. Fifteen further programs added in the second round
cover a JSON parser, stdio file operations, arbitrary-precision decimal
arithmetic, a backtracking regex matcher, Huffman coding, a chained hash table,
extended math functions, four sorting algorithms, bit operations/rotates,
base64 and CRC32, Dijkstra with a binary heap, printf/scanf format edge cases,
`va_copy`/`vprintf` forwarding, fnmatch/strftime/strtol, and C initializer and
control-flow shapes. The last four kernels include a faithful SHA-256
(streaming update/final), a DEFLATE inflate (stored, fixed and dynamic
Huffman blocks), a CoreMark-like integer kernel (list sort, matrix multiply,
state machine, CRC16, qsort) and a Dhrystone-like benchmark (records, recursion,
string compare, switch, pointer chains). Five multi-file projects exercise several translation
units, shared local headers, `extern` globals/arrays/strings and function
declarations across files, by-value struct parameters and returns, and colliding
`static` global/function names in different files, including separate `-c`,
`-S` and `-E` checks at every optimisation level: `project_multi` is the small
smoke project; `interp` (1500 lines) is a script interpreter with a test script
covering functions, recursion, loops, operator precedence and global/local
scopes; `ray` (1366 lines) is a ray tracer producing a deterministic PPM P3
text image plus probe, bounce and image-statistic reports; `lz` (1119 lines) is
a bit-packed LZSS compressor/decompressor with pattern generators, boundary
cases, self checks and corruption checks; `chess` (1527 lines) is a legal chess
move generator with castling, en passant and promotion plus perft counts for six
positions and validation suites. Stdout and exit status are compared with FTLC
at `-O0`, `-O1` and `-O2`.

## Benchmarks

`rux/ccdriver/bench` has four compute-heavy programs (`loops.c`, `sieve.c`,
`matmul.c`, `fib.c`) and `run.sh`, which builds each program with the Rux driver
at `-O0` and `-O1` and with the FTLC reference at `-O2`, then prints the average
wall time in milliseconds of running each binary (`BENCH_ROUNDS` runs, default
5):

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-e2e \
sh rux/ccdriver/bench/run.sh
```

Measured numbers in the current session (GNU/Linux x86-64, `BENCH_ROUNDS=10`,
ms per run; the same-session baseline before the ccemit changes was 53.17 /
14.70 / 13.68 / 12.27, total 93.82 ms):

| program | Rux -O0 | Rux -O1 | FTLC -O2 |
|---|---:|---:|---:|
| fib     | 123.81 | 50.23 | 9.05 |
| loops   | 29.99 | 12.81 | 8.90 |
| matmul  | 67.87 | 10.00 | 4.38 |
| sieve   | 35.62 | 11.59 | 8.87 |
| total   | 257.29 | 84.63 | 31.20 |

The new kernel tests are also runnable: `76_sha256` runs in 29 ms at `-O1`
(FTLC 9 ms), `77_inflate` 3 ms, `78_coremark` 5 ms and `79_dhrystone` 6 ms
(FTLC 3-4 ms for the last three).

### Compile time

`rux/ccdriver/bench/compile_time.sh` builds each large multi-file test project
(`interp`, `ray`, `lz`, `chess`, four `.c` files each) at `-O0`, `-O1` and
`-O2` with the Rux driver and with the FTLC reference (`FTLC_NOCACHE=1`),
averaging `COMPILE_ROUNDS` builds (3 below). The Rux driver's stage binaries
were already built by an earlier invocation, so these numbers exclude the
one-time compiler build; FTLC caching is disabled on every run. Milliseconds
per full project build, before and after the driver speedups:

| project | -O | Rux before | FTLC before | ratio | Rux after | FTLC after | ratio |
|---|---|---:|---:|---:|---:|---:|---:|
| interp | -O0 | 290.0 | 11.7 | 24.8x | 100.1 | 10.8 | 9.3x |
| interp | -O1 | 1796.5 | 16.5 | 108.9x | 402.0 | 22.1 | 18.2x |
| interp | -O2 | 1809.1 | 17.5 | 103.4x | 470.5 | 19.3 | 24.4x |
| ray    | -O0 | 590.7 | 14.6 | 40.5x | 187.7 | 14.6 | 12.9x |
| ray    | -O1 | 2477.2 | 30.3 | 81.8x | 494.3 | 24.8 | 19.9x |
| ray    | -O2 | 2484.6 | 24.9 | 99.8x | 557.2 | 22.3 | 25.0x |
| lz     | -O0 | 406.1 | 15.7 | 25.9x | 120.6 | 11.9 | 10.1x |
| lz     | -O1 | 2005.0 | 19.9 | 100.8x | 410.9 | 18.2 | 22.6x |
| lz     | -O2 | 2259.6 | 19.7 | 114.7x | 421.5 | 21.2 | 19.9x |
| chess  | -O0 | 371.3 | 11.3 | 32.9x | 145.1 | 11.0 | 13.2x |
| chess  | -O1 | 2350.0 | 16.3 | 144.2x | 474.3 | 19.5 | 24.3x |
| chess  | -O2 | 2133.6 | 18.1 | 117.9x | 470.8 | 16.8 | 28.0x |

After trimming the `-O1` pass list to the 19 entries used on the plain lowering
(same-session `COMPILE_ROUNDS=5` measurement):

| project | -O | Rux ms | FTLC ms | ratio |
|---|---|---:|---:|---:|
| interp | -O0 | 95.9 | 11.4 | 8.4x |
| interp | -O1 | 157.8 | 15.6 | 10.1x |
| interp | -O2 | 163.6 | 15.0 | 10.9x |
| ray    | -O0 | 152.8 | 13.0 | 11.8x |
| ray    | -O1 | 231.8 | 20.9 | 11.1x |
| ray    | -O2 | 232.5 | 20.7 | 11.2x |
| lz     | -O0 | 127.6 | 10.5 | 12.2x |
| lz     | -O1 | 190.1 | 17.6 | 10.8x |
| lz     | -O2 | 194.0 | 17.8 | 10.9x |
| chess  | -O0 | 125.8 | 9.1 | 13.8x |
| chess  | -O1 | 200.1 | 15.8 | 12.7x |
| chess  | -O2 | 199.8 | 15.4 | 13.0x |

Where the time went (profiling `interp -O1`: 1777 ms total, 321 ms with no
passes): about 1456 ms was the per-unit pass chain and its shell plumbing.
`strace -f` saw 1051 successful `execve`s for that one build (4738 execve
lines including PATH probes), mostly hundreds of `grep`, `cat`, `mv`, `rm`,
`find`, `dirname` and `basename` helpers around only 240 pass-program runs
(60 passes x 4 translation units), plus repeated concatenation of `meta.rux`
metadata before full-format passes because every pass prints plain IR again.

The driver now precomputes the pass list and its full/plain tags once per
invocation (one `grep` over all pass sources instead of two per pass per
unit), runs passes over two alternating IR files with no per-pass temp name
or `mv`, drops the unused metadata/IR fixup intermediates (rename/cleanup in
one `awk`, `cat meta IR |` directly into full-format passes and `ccemit`),
uses shell parameter expansion in place of `dirname`/`basename`, and checks
stage staleness with shell globs instead of `find`. The four translation
units of a project are compiled concurrently as bounded background jobs
(`FTLC_RUX_JOBS`, online CPUs by default); the stage programs are still built
once in the parent first. With the trimmed pass list the same `interp -O1`
build performs far fewer pass-program runs and takes about 160 ms; the
remaining time is the per-unit preprocessor/header expansion and the pass
processes reading and printing the IR.
