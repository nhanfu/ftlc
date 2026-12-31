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
objects can be linked later by another driver invocation. `.a` archive inputs
are expanded with `ar` into temporary member objects in the link; `-lNAME`
searches the `-L` directories for `libNAME.a` and expands it the same way
(before falling back to passing the option to `ccelf`). The default `-lc -lm`
and any other libraries are passed to `ccelf`, which links libc and libm
dynamically; `ccelf` itself does not read archives.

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

4. Function-pointer values are per-translation-unit ids in the lowering but
   the external-call ABI uses addresses. Before `ccemit`, `fpnorm.awk` strips
   the synthetic `main`, renames `__rux_user_main` and `@__rux_pf_N` calls,
   converts function-id stores/returns/selects/phis and pointer comparisons
   into symbol addresses, and makes ccsema's id-to-address Select conversion
   pass existing addresses through. It also writes the `.type NAME,@function`
   directives needed by `ccasm`/`ccelf` for address-taken functions; `ccasm`
   then emits `pc32f` relocations and `ccelf` binds function PC32 references
   through the PLT.
5. `rux/ccast` discards the `inline` storage class; `meta.rux` notices inline
   function declarations in the token stream and marks their `fndef` so
   `ccemit` emits `.weak` instead of `.globl`. Static inline functions stay
   local, and a strong definition still overrides a weak inline one.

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

The 98 single-file programs plus the eight multi-file projects under `tests/`
cover return values, `#define`, local `#include` (macros and a header
function), arithmetic, branches, loops, calls/recursion, pointers, switch,
integer widths, `putchar`/`abs`/`exit` (including a `void exit` declaration),
globals, static locals, string literals, `float`/`double`, more than six
arguments, initializers and `printf` (including a floating-point argument,
which exercises `%al`), plus 32 programs that print with `printf` over structs,
unions, bit-fields, nested and designated initializers, arrays, pointers and
pointer chains, function pointers, floating-point arrays and mixed arguments,
globals and relocations, volatile locals, and large unsigned conversions; the
system-header programs (`stdio.h` through `math.h`, libc globals and `-lm`);
variadic libc calls and user-defined variadic functions; 15 programs added in
the second round (JSON, stdio files, bignum, regex, Huffman, hash table, math,
sorting, bit ops, base64/CRC32, Dijkstra, printf/scanf formats, `va_copy`,
POSIX misc, initializer/control shapes, and the SHA-256, inflate, CoreMark-like
and Dhrystone-like kernels). The four programs added in this round cover a
large ABI matrix of small/big structs and unions, variadic stress with ten
doubles/ints and forwarded `va_list`, deep static-local state and a function
pointer edge suite (tables, returns, parity, variadic function pointers and
libc function addresses). The eight multi-file projects are the previous
`project_multi`, `interp`, `ray`, `lz` and `chess` plus `fnptr_lib` (cross-file
function pointer tables, returns, callbacks, variadic helpers and libc
pointers), `inline_multi` (`static inline` and plain `inline` in a shared
header with static locals) and `bigstruct_multi` (big/mixed structs passed and
returned across files). Every project is also checked as separate `-c` objects
linked directly, as an `ar` archive linked directly, via `-L DIR -lNAME`, as
`-S` assembly linked later, and with `-E` preprocessing. `rux/cctests/reduced`
adds listed front-end failures for computed goto, `long double`, struct `va_arg`
and libc variadic function pointers. Stdout and exit status are compared with
FTLC at `-O0`, `-O1` and `-O2`.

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
averaging `COMPILE_ROUNDS` builds (5 below). The Rux stage binaries were
already built by an earlier invocation, so these numbers exclude the one-time
compiler build; FTLC caching is disabled on every run. Milliseconds per full
project build (a same-session `COMPILE_ROUNDS=5` run):

| project | -O0 Rux | -O0 FTLC | ratio | -O1 Rux | -O1 FTLC | ratio |
|---|---:|---:|---:|---:|---:|---:|
| interp | 93.7 | 11.9 | 7.9x | 148.5 | 16.0 | 9.3x |
| ray    | 164.3 | 12.8 | 12.8x | 224.9 | 19.4 | 11.6x |
| lz     | 132.2 | 11.4 | 11.6x | 189.0 | 17.3 | 10.9x |
| chess  | 121.9 | 10.8 | 11.3x | 196.7 | 15.2 | 12.9x |

The `-O2` runs in the same session were 149.5 / 285.7 / 175.3 / 189.2 ms
(10.3x / 12.6x / 10.2x / 12.5x). The remaining ratio is mostly the price of
the verified Rux stage programs and preprocessing the system headers per
unit, not shell plumbing.

#### Where the time goes

Profiling one large unit (`interp/parser.c`, 487 lines, 2.1k IR lines) with
per-command timestamps gives the following representative breakdown (ms; the
driver's stage binaries are warm, jobs=one for the measurement):

| step | -O0 | -O1 |
|---|---:|---:|
| driver startup, argument parsing, build freshness check | ~7 | ~8 |
| `pp` (preprocess source and system headers) | 16-23 | 16-23 |
| `sed` strip `#` marker lines | 1.5 | 1.5 |
| `meta` (metadata parse) | 5-6 | 6-8 |
| shell module-line parse / `synth.c` generation | 1 | 1 |
| `pf` fed into `lower` through a pipe | 10 | 10 |
| strip synthetic main / tree passes (19 programs) | (in `fpnorm`) | 2.5 + 55-65 |
| `inline`, `va` | 0 / 1.7 | 2 / 1.5 |
| `fpnorm.awk` (normalise function pointers, strip/rename) | 4.5 | 4 |
| `ccemit` | 3.2 | 3 |
| append `.type` lines | 2 | 2 |
| `ccasm` | 8-13 | 6-12 |
| fork/wait/temp cleanup/remainder | ~8 | ~8 |

The multi-file projects run their four units in parallel (bounded by
`FTLC_RUX_JOBS`), so the wall time is roughly the slowest unit plus the link,
about 95-165 ms at `-O0` and 150-225 ms at `-O1` on the projects above.

Cheap costs removed in this round, each visible in the table above:

- The compiler freshness check now uses one `.compiler.stamp` plus a cached
  `pass.tags` list. When no Rux source is newer than the stamp, the driver
  checks that the binaries exist and walks the source globs once, then copies
  the pass tags with shell builtins instead of running recursive staleness
  checks for all 28 stage programs and grepping all pass sources per
  invocation.
- The `-O1` pass list and tags are cached with the compiler build; `-O0`
  does not run the pass preparation at all.
- `pf` output is piped directly into `lower`, removing `unit.pf.c` and
  `lower.c` and the intermediate write/read; `ccemit` writes assembly
  directly to the final `.s` path instead of `unit.s` plus `cp`.
- The synthetic-main strip/rename `sed` is only needed before `-O1` passes;
  at `-O0` `fpnorm.awk` does the strip/rename and emits the `.type` lines in
  the same pass. `fntypes.awk` is gone, its `.type` output is a side file
  from `fpnorm.awk`.
- `fpnorm.awk` runs under `mawk` when available (falling back to the system
  `awk`), only scans definition lines for the highest value id and uses
  string prefix/index checks instead of many regex matches per IR line.
- The module line is parsed for `fndef` names with shell builtins instead of
  `tr | sed` plus subshell loops.
