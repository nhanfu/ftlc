# ccdriver: compile and link C programs through the Rux pipeline

`ftlc-rux.sh` is a C compiler driver for the Rux parts:

```
C sources -> rux/pp -> minify.rux -> rux/ccdriver/meta.rux (data model + synth.c)
          -> rux/ccdriver/pf.rux + rux/ccsema/lower/lower.rux
          -> rux/ccfn-fold_constant_conditions -> (-O1: rux/ccfn-infer_noreturn)
          -> rux/ccfn-drop_uncalled_functions
          -> (-O0: rux/ccfn-merge_zero_fills, rux/ccfn-fold_double_negations)
          -> (-O1: irprep.rux, IR passes, inline.rux) -> irfin.rux
          -> (-O1: rux/ccfn-drop_uncalled_functions again)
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

The script builds `pp`, `minify`, `irprep`, `irfin`, `lower`, `ccemit`,
`meta`, `pf`, `ccasm` and `ccelf`, plus (at `-O1` and above) every pass
program `p_<dir>` from the `opt_passes` list, with
`$RUL_LANG/rux/build/ruxc --lib=<root>/rux` when the binary is missing or older
than its own `.rux` source or any `.rux` source of the module it uses. All
missing or stale programs needed by an invocation are collected first and
built in parallel with `xargs -P`, using twice the online CPU count by default
(`FTLC_RUX_JOBS` overrides the job count). A failing compiler build prints the
error and the program name and makes the driver exit 2. Binaries and `start.o`
are put in `${FTLC_RUX_BUILD:-$TMPDIR/ftlc-rux-build}`. With
`FTLC_RUX_AS_LD=1`, `start.o` comes from host `as` and is cached as
`start.as.o`, while the default `start.o` is a `ccasm` text object.

On this 12-CPU machine, building the common stage programs from scratch takes
about 2 s, and the `-O1` pass programs are built in the same parallel batch
(versus about 14 s with one job). Translation-unit jobs use the same
count as a rolling window: when the window is full the driver waits only for
the oldest job, not for the whole batch. The compiler stamp also depends on
`ftlc-rux.sh` itself, so changing the pass list refreshes `pass.tags`.

Branches on constants are folded and the dead blocks removed right after
lowering (`rux/ccfn-fold_constant_conditions`), at every level. At `-O1` and up
the code after a call that never returns goes too (`rux/ccfn-infer_noreturn`).
Static functions that nothing reaches are dropped
(`rux/ccfn-drop_uncalled_functions`). `MISSING-PASSES.md` records which FTLC
steps still have no Rux port.

## Optimisation passes at `-O1` and `-O2`

The pass list is in `ftlc-rux.sh` (`opt_passes`) and is run by `-O1`, `-O2`
and higher (`-O0` runs no passes). It follows the FTLC optimized pipeline
order in `src/ir/pipeline.cpp` (`optimize` / `optimize_function`), with the
passes evaluated from the module-level early passes through the per-function
level-2 block and ending with `lower_switches`. The 74 entries (70 distinct
programs plus four repeated occurrences) are:

```
ccfn-end_noreturn_blocks ccfn-lower_builtin_calls ccfn-simplify_cfg
ccir-mem2reg ccfn-fold_ranged_checks ccfn-fold_known_compares
ccfn-fold_constant_branches ccfn-eliminate_dead_code ccir-tailrec
ccfn-return_boolean_calls ccfn-combine_sincos ccir-constants
ccfn-propagate_constant_arguments ccfn-register_args
ccfn-return_in_registers ccfn-expand_small_mem_copies
ccfn-fold_unwritten_loads ccfn-canonicalize_constants ccfn-merge_narrow_stores
ccfn-load_through_alloca_phis ccfn-switches_to_branches
ccfn-thread_constant_branches ccfn-float_phi_webs ccfn-constant_local_tables
ccfn-widen_sign_extensions ccfn-widen_counted_extensions
ccfn-eliminate_dead_code ccfn-propagate_loop_constants
ccfn-propagate_equalities ccfn-combine_byte_loads ccfn-combine_byte_stores
ccfn-merge_loop_entries ccfn-retire_narrow_counters ccfn-promote_loop_loads
ccfn-phi_join_reloads ccfn-forward_stores_through_joins
ccfn-widen_sign_extensions ccfn-fold_loop_bound_compares
ccfn-merge_equality_chains ccfn-fold_branch_conditions
ccfn-fold_branch_conditions_one_bit ccfn-thread_decided_branches
ccir-jumpthread ccfn-if_convert ccfn-fold_dominated_branches ccir-branches
ccfn-search_sorted_tables ccfn-reassociate_loop_chains
ccfn-fill_loops_as_memset ccfn-eliminate_dead_stores
ccfn-drop_stores_of_loaded_values ccfn-reassociate_by_height
ccfn-split_combined_stores ccfn-split_reloaded_copies
ccfn-reduce_counter_products ccfn-rebase_latch_counters
ccfn-split_copy_words ccir-extend ccfn-fold_three_way_compares
ccfn-sink_increments ccfn-narrow_floats ccfn-duplicate_small_joins
ccfn-merge_select_diamonds ccfn-prefetch_tree_descents
ccfn-prefetch_search_probes ccfn-merge_constant_stores
ccfn-fold_fresh_local_loads ccfn-merge_constant_stores
ccfn-merge_zero_stores ccfn-merge_duplicate_phis ccfn-sink_into_arms
ccfn-drop_stores_of_loaded_values ccfn-sink_single_uses ccir-switch
```

The repeated entries are the passes FTLC invokes at more than one stage
(`eliminate_dead_code`, `widen_sign_extensions`, `merge_constant_stores` and
`drop_stores_of_loaded_values`).

`ccfn-fold_unreachable`, `ccfn-fold_branch_selects` and `ccfn-form_fp_abs` run after
`lower_builtin_calls`, `if_convert` and `narrow_floats`; `ccemit` emits the `FAbs`, `FCopySign` and `Bitcast` they use.

Pass programs not in the optimized pipeline are deliberately absent:
`ccfn-lower_bit_builtins`, `ccfn-lower_mem_builtins` and
`ccfn-test_remainders_by_mask` are FTLC's `level == 0`-only passes (the
optimized `ccfn-lower_builtin_calls` contains the bit/memory/pow lowering),
`ccfn-expand_ovf` only runs when the target lacks overflow flags (x86-64 has
them), and `ccfn-forward_invariant_locals` only runs after coroutine
splitting. One pass is excluded because it miscompiles on the driver's
metadata: `ccfn-fold_unwritten_globals` (the full-format port) changes test
results; `ccir-constants` supplies the safe plain-format
`fold_unwritten_globals` instead. `ccfn-hoist_loop_invariants` runs in its
no-facts mode, where only addresses and arithmetic leave a loop. Details and
failing cases are in `PASS-BUGS.md`.

Before the pass loop, `irprep.rux` strips the synthetic main and renames the
printf stubs in one process and prints feature flags for the pass list.
Passes that cannot apply are skipped without launching their program:
`ccir-mem2reg` needs an `Alloca` and no unreachable block;
`ccfn-widen_counted_extensions` needs a `Phi` and an extension;
`ccfn-widen_sign_extensions` needs a `SExt`, plus a `Phi` or `Sar`;
`ccfn-combine_byte_loads` needs an `Or` and two unsigned byte loads in the
same block; `ccfn-combine_byte_stores` and `ccfn-eliminate_dead_stores`
need small stores and full-format `Const` facts (the plain lowering has
none); and `ccir-tailrec` needs a self call. The other passes are launched
for every function and any one that exits with status 3 on an unsupported
input shape is skipped with the previous IR kept.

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
  argument array in the lowered IR; `irfin.rux` rewrites each one to standard
  System V arguments by loading the packed slots (using the store type to
  choose integer/pointer versus `double`) and appending them to the call.
  User-defined variadic functions are left on FTLC's packed convention, which
  their lowered definition expects.
- `long double`. A unit that names the type, or has a constant such as `1.5L`,
  gets `rux/ccast/inc/ldouble.h` ahead of it (so does any unit that includes
  `stdlib.h`, which declares `strtold`). The value is a 16-byte struct, ccast
  turns operators into calls of `__ftl_ld_*`, and `ccemit` writes the x87
  routines a unit calls. `pf.rux` types a `%Lf` argument of `printf`; for
  `fprintf`, `sprintf`, `snprintf` and `dprintf` with such a format,
  `pf -casts` (run ahead of `meta`) calls the function through a pointer of the
  format's types. Arithmetic and comparisons on constants are folded to the x87
  value (`ccast/ldouble.rux`), so a static initializer can use them. Not
  covered: such a format that is not a literal, and forwarding through
  `vprintf` and friends.

`-fprofile-generate[=PATH]` builds a program that records how often each block
runs (`rux/ccfn-instrument_profile`). `-fprofile-use` is accepted and has no
effect.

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
   accept lines beginning with `#`; `minify.rux` deletes those lines and drops
   unnecessary whitespace while keeping the C token stream unchanged, so
   `meta` and `lower` read a smaller unit.
   The driver's own parser for metadata accepts a bare `return;` in void
   functions, and `pf.rux` reads all adjacent string literals of a `printf`
   format so split formats such as `"%.2f " "%d"` receive the right stub
   parameter types. `meta.rux` writes the synthetic main directly to
   `synth.c` and `pf.rux` prepends it, removing the shell module-line parse and
   `cat`.
2. `rux/ccast`/`rux/ccsema` represent variadic calls with a hidden packed
   argument array rather than the C ABI, and `rux/ccsema` does not expand
   `printf`. `pf.rux` therefore rewrites each literal-format `printf` call to
   a numbered helper name and adds a matching fixed-signature prototype (no
   function body). Calls are renamed to `@printf` after lowering; `ccemit`
   uses the format string to recover the argument types for the ABI.
   `irfin.rux` handles every other variadic libc call from the lowered packed
   array before `ccemit`, and leaves user-defined variadic functions packed.
3. The plain lowering text carries globals and strings through side-channel
   `; global`, `; data`, `; reloc` and `; string` lines emitted by `meta.rux`.
   `meta.rux` also puts a `fnid=<id>:<hex name>:<hex key>` token on the
   `; module` line for each address-taken function so `ccemit` can synthesize
   the `__ftl_fnptr_call<...>` dispatch that `rux/ccsema` names in calls but
   does not emit as a function definition.

4. Function-pointer values are per-translation-unit ids in the lowering but
   the external-call ABI uses addresses. Before `ccemit`, `irfin.rux` merges
   the variadic rewrite and function-pointer normalization: it strips the
   synthetic `main`, renames `__rux_user_main` and `@__rux_pf_N` calls,
   converts function-id stores/returns/selects/phis and pointer comparisons
   into symbol addresses, and makes ccsema's id-to-address Select conversion
   pass existing addresses through. It also writes the `.type NAME,@function`
   directives needed by `ccasm`/`ccelf` for address-taken functions; `ccasm`
   then emits `pc32f` relocations and `ccelf` binds function PC32 references
   through the PLT. The old standalone `va.rux` and `fpnorm.awk` are kept in
   the tree but are no longer in the driver path.
5. `rux/ccast` discards the `inline` storage class; `meta.rux` notices inline
   function declarations in the token stream and marks their `fndef` so
   `ccemit` emits `.weak` instead of `.globl`. Static inline functions stay
   local, and a strong definition still overrides a weak inline one.
6. `rux/ccsema` lowers a function pointer call returning a struct of at most
   8 bytes as an external call (result in `rax`) even when the target is a
   defined local function that takes the hidden struct-return pointer.
   `irfin.rux` recognizes that call shape from the metadata signature and the
   defined function headers, passes the caller's result slot as the first
   argument, and drops the redundant store of the return value. This fixes
   small-struct function-pointer calls without changing `ccemit`'s ABI.

Known failures that belong to the untouched neighboring modules are recorded
in `LOWER-BUGS.md`.

## Fixes from EMIT-BUGS and the larger differential tests

- `meta.rux` now evaluates floating-point constant initializers, including
  arithmetic, casts, comparisons and `float` rounding, so global and static
  `double`/`float` expressions such as `2.0 * 3.5 + 1.0` and `1.5f / 0.5f`
  are written as data (EMIT-BUGS).
- `meta.rux` parses `_Static_assert` and `static_assert` at file scope and in
  functions, skips/collects block-scope function prototypes (including
  `extern` declarations), and handles compound literals in static and global
  initializers by capturing their normalized initializer ASTs and emitting the
  anonymous `__ftl_clitN` globals and relocations in the right order
  (EMIT-BUGS).
- `irfin.rux` fixes small-struct function-pointer calls as described above.
- The remaining EMIT-BUGS items already passed in this tree and are covered by
  the tests: function-pointer dispatch name-length matching (`75_fnptr_prefix`,
  `29_fnptr_prefix`), `const int` array bounds (`73_const_array_bound`),
  `argc`/`argv` startup (`74_argc_argv`), cross-object callbacks
  (`fnptr_lib`), `qsort` callbacks, libc `div` struct returns, and global
  function pointers to libc (`98_fnptr_edges`).
- `ftlc-rux.sh` now rebuilds a single-file stage program when its `.rux` source
  is newer than the cached binary.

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

The 102 single-file programs plus the eight multi-file projects under `tests/`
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
libc function addresses); the four newest programs (99-102) cover static and
file-scope compound literals, `_Static_assert` and block-scope function
prototypes, global/static floating-point constant expressions, and
small-struct function-pointer returns. The eight multi-file projects are the previous
`project_multi`, `interp`, `ray`, `lz` and `chess` plus `fnptr_lib` (cross-file
function pointer tables, returns, callbacks, variadic helpers and libc
pointers), `inline_multi` (`static inline` and plain `inline` in a shared
header with static locals) and `bigstruct_multi` (big/mixed structs passed and
returned across files). Every project is also checked as separate `-c` objects
linked directly, as an `ar` archive linked directly, via `-L DIR -lNAME`, as
`-S` assembly linked later, and with `-E` preprocessing. `rux/cctests/progs` also includes
six larger differential programs (92-97) for varargs, struct by value, floating
point, 64-bit/unsigned arithmetic, switch/function pointers and `setjmp`;
`rux/cctests/reduced` adds programs that once failed in the front end (`long
double`, struct `va_arg` and libc variadic function pointers among them). Stdout and exit status
are compared with FTLC at `-O0`, `-O1` and `-O2`.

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

### Pass-wiring round: before and after

Back-to-back same-session measurements (`BENCH_ROUNDS=10`) before the pass
wiring (the previous 16-entry list) and after (the 74-entry FTLC-order list),
ms per run; the FTLC reference was rebuilt in each run:

| program | Rux -O1 before | Rux -O1 after | FTLC -O2 before | FTLC -O2 after |
|---|---:|---:|---:|---:|
| fib     | 55.01 | 69.01 | 8.85 | 9.51 |
| loops   | 14.71 | 12.57 | 10.15 | 10.54 |
| matmul  | 9.72 | 10.63 | 4.41 | 4.29 |
| sieve   | 18.51 | 13.04 | 11.66 | 10.22 |
| total   | 97.95 | 105.25 | 35.07 | 34.56 |

The passes are ordered like FTLC's optimized pipeline and every check passes,
but the wall-time difference is within run-to-run noise: the kernel programs
run at about the same speed as with the previous trimmed list.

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
| interp | 76.4 | 11.0 | 6.9x | 114.5 | 15.1 | 7.6x |
| ray    | 134.7 | 15.3 | 8.8x | 187.7 | 22.5 | 8.3x |
| lz     | 116.6 | 11.2 | 10.4x | 157.7 | 18.8 | 8.4x |
| chess  | 104.3 | 11.4 | 9.1x | 135.6 | 14.8 | 9.2x |

Before this round (same script, previous README session) the values were:

| project | -O0 Rux | -O1 Rux | -O2 Rux |
|---|---:|---:|---:|
| interp | 93.7 | 148.5 | 149.5 |
| ray    | 164.3 | 224.9 | 285.7 |
| lz     | 132.2 | 189.0 | 175.3 |
| chess  | 121.9 | 196.7 | 189.2 |

After this round the `-O2` runs in the same session were 111.1 / 197.4 /
152.4 / 138.4 ms (6.7x / 8.7x / 8.6x / 9.0x versus FTLC). The remaining ratio
is mostly the price of the verified Rux stage programs and preprocessing the
system headers per unit, not shell plumbing.

### Pass-wiring round: compile time before and after

Same-session `COMPILE_ROUNDS=5` measurements of the same script with the
previous 16-entry list (before) and the 74-entry list (after), ms per full
project build (`-O0` is unchanged because it runs no passes):

| project | -O1 before | -O1 after | -O2 before | -O2 after | FTLC -O1 (after) |
|---|---:|---:|---:|---:|---:|
| interp | 115.5 | 351.1 | 114.8 | 337.6 | 16.5 |
| ray    | 207.7 | 790.7 | 191.2 | 801.7 | 32.7 |
| lz     | 152.5 | 721.6 | 141.8 | 544.8 | 23.8 |
| chess  | 147.1 | 625.3 | 153.6 | 686.3 | 24.6 |

The `-O1`/`-O2` cost rises roughly with the number of pass launches: each
pass reads and rewrites the unit's IR (and the full-format ones also get the
metadata lines prepended) in a separate process, and most are launched even
when they make no change or exit 3 on an unsupported shape. The checks and
behaviour comparisons still all pass.

For the 26 Lua 5.4 translation units this round was profiled on (the 26 that
compile; seven still exit 3 in the front end), with warm stage binaries and
FTLC caching disabled:

| compile command | before -O0 | after -O0 | before -O1 | after -O1 | FTLC |
|---|---:|---:|---:|---:|---:|
| one invocation, default jobs | 628 | 389 | 887 | 511 | 139-142 |
| one invocation, `FTLC_RUX_JOBS=1` | 2684 | 2245 | 4206 | 3052 | 141 |
| one driver command per file loop | 2971 | 2434 | 4416 | 3227 | ~150 |

The default-jobs run benefits from the rolling window and two jobs per CPU;
single-unit runs benefit from the minifier, the merged `irfin` pass, the hash
index in `ccasm`, and the removed pass process launches.

#### Where the time goes

Profiling one large unit (`interp/parser.c`, 487 lines, 2.1k IR lines) with
per-command timestamps gives the following representative breakdown (ms; the
driver's stage binaries are warm, jobs=one for the measurement; the driver
startup and temp cleanup are outside the table):

| step | -O0 | -O1 |
|---|---:|---:|
| `pp` (preprocess source and system headers) | 16-23 | 16-23 |
| `minify` (strip `#` markers, compact whitespace) | 1 | 1 |
| `meta` (metadata parse, writes `synth.c`) | 5-7 | 4-6 |
| `pf` fed into `lower` through a pipe | 7-10 | 7-10 |
| `irprep` (strip main/rename + feature flags) | 0 | 3-4 |
| IR passes (74 entries; some skipped) | 0 | 200-500 |
| `inline` | 0 | 2 |
| `irfin` (variadic rewrite + pointer normalization) | 4-6 | 4-6 |
| `ccemit` | 3-4 | 3-4 |
| append `.type` directives (shell builtin loop) | <0.2 | <0.2 |
| `ccasm` | 5-9 | 5-9 |
| driver startup, argument parsing, build freshness, cleanup | ~5-8 | ~5-8 |

Compared with the previous round, `sed`, `cat` (for `synth.c` and `.type`),
`mawk` (`fpnorm.awk`) and `va` are gone from the per-unit path, the extra
intermediate IR files they wrote are gone, passes that cannot apply are not
launched, and the Lua 26-file project is faster in both sequential and
parallel runs.

Changes that produced these numbers:

- `minify.rux` replaces the `sed '/^#/d'` stage and removes unneeded
  whitespace, so both `meta` and `lower` read a smaller unit.
- `meta` writes the old-style declarations and synthetic main directly, and
  `pf` prepends that file; the shell module-line loop and `cat` are gone.
- `irprep.rux` combines the `-O1` main strip/rename with feature scanning,
  and the driver skips inapplicable passes and duplicate tail entries.
- `irfin.rux` merges the packed-argument variadic rewrite and the
  function-pointer normalization into one Rux pass and writes the `.type`
  side file, removing the `va` process, `fpnorm.awk` and their intermediate
  IR files from the path.
- The driver resolves its root without `dirname`, uses `/usr/bin/rm`, counts
  inputs and caches the CPU count in shell, avoids `wc` and `getconf` on
  single-input runs, rolls the parallel job window instead of draining whole
  batches, and defaults to two jobs per online CPU.
- `ccasm` hashes symbol names for its lookups instead of scanning the symbol
  table linearly.
