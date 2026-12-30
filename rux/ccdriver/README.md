# ccdriver: compile one C file through the Rux pipeline

`ftlc-rux.sh` drives the Rux parts end to end:

```
C source -> rux/pp -> fixups -> rux/ccdriver/meta.rux (data model)
         -> rux/ccsema/lower/lower.rux -> (-O1: IR passes) -> rux/ccemit -> as -> ld
```

No host C/C++ compiler is invoked. The only external tools are `as` and `ld`
(plus `sed` and `awk` for small text fixups described below).

## Usage

From the repository root:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-e2e \
rux/ccdriver/ftlc-rux.sh FILE.c -o OUT [-O0|-O1]
```

`FILE.c` and `OUT` may be relative or absolute. `-O0` is the default; `-O1`
runs the ported IR passes listed below between lowering and `ccemit`. Exit
status is 0 on success; otherwise the failing stage's status is returned (for
example 3 when the lowering or `ccemit` refuses the input).

## Build caching

The script builds `pp`, `lower`, `ccemit`, `meta` and `pf` with
`$RUL_LANG/rux/build/ruxc --lib=<root>/rux` when the binary is missing or older
than any `.rux` source of the module it uses. At `-O1` it also builds each pass
binary lazily (as `p_<dir>`) before running it. Binaries and `start.o` are put
in `${FTLC_RUX_BUILD:-$TMPDIR/ftlc-rux-build}`.

## Optimisation passes at `-O1`

The pass list is in `ftlc-rux.sh` (`opt_passes`), in the order the FTLC
pipeline runs them. Each pass is a separate Rux program provided by its
`rux/ccfn-*` or `rux/ccir-*` directory:

```
ccir-constants ccfn-lower_bit_builtins ccfn-lower_mem_builtins
ccfn-simplify_cfg ccfn-fold_known_compares ccfn-eliminate_dead_code
ccfn-fold_ranged_checks ccir-tailrec ccfn-hoist_loop_invariants
ccfn-thread_constant_branches ccfn-widen_counted_extensions
ccfn-propagate_equalities ccfn-combine_byte_loads ccfn-combine_byte_stores
ccfn-merge_loop_entries ccfn-retire_narrow_counters ccfn-phi_join_reloads
ccfn-fold_known_compares ccfn-eliminate_dead_code ccir-jumpthread
ccfn-fold_loop_bound_compares ccfn-fold_ranged_checks
ccfn-eliminate_dead_stores ccfn-combine_byte_loads
ccfn-reassociate_by_height ccfn-split_combined_stores
ccfn-split_reloaded_copies ccfn-reduce_counter_products
ccfn-rebase_latch_counters ccir-extend ccfn-fold_three_way_compares
ccir-jumpthread ccfn-sink_increments ccfn-merge_select_diamonds
ccfn-merge_constant_stores ccfn-fold_fresh_local_loads
ccfn-eliminate_dead_code ccfn-merge_zero_stores ccfn-merge_duplicate_phis
ccfn-expand_ovf ccfn-test_remainders_by_mask ccfn-sink_into_arms
ccfn-drop_stores_of_loaded_values ccfn-sink_single_uses ccir-switch
```

Passes whose program reads the plain lowering text get the current IR
directly. Passes that use `irlib.ir` or the full-format reader get the
`meta.rux` metadata lines prepended again (the pass output itself is plain
format, so the metadata is re-prepended for each such pass). A pass that exits
non-zero (its documented unsupported input shape) is skipped and the IR is
left as it was; if `ccemit` rejects the final optimised IR, the driver retries
without the passes so compilation still succeeds with the `-O0` IR.

### Left out

- `ccir-branches`: produces wrong switch results and invalid IR on the tests;
  see `PASS-BUGS.md` (examples `tests/09_switch.c`,
  `ccemit/tests/14_switch_negative.c`, `ccemit/tests/19_mixed.c`).
- `ccfn-fold_constant_branches`: leaves a dangling `Switch` target after
  removing unreachable blocks on `ccemit/tests/13_switch.c`; see `PASS-BUGS.md`.
- `ccfn-forward_stores_through_joins`, `ccfn-fold_dominated_branches`,
  `ccfn-narrow_floats`, `ccfn-promote_loop_loads`,
  `ccfn-reassociate_loop_chains`, `ccfn-widen_sign_extensions`: require
  full-format `Const` instructions / function keys that the Rux lowering text
  does not print, so they refuse the lowered IR (exit 3) on ordinary inputs;
  see `PASS-BUGS.md`.
- `ccir-mem2reg`: `promote_allocas` introduces `Phi` instructions that
  `ccemit` does not support; see `PASS-BUGS.md`.

`ccir-ref` is a reference harness directory, not an IR pass program.

## Supported input

- `#define` object and function-like macros.
- `#include "local.h"` (the directory of the source file is also passed as
  `-I` so angle includes of local headers work).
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
  `printf`. Linking is dynamic:

  ```sh
  ld -dynamic-linker /lib64/ld-linux-x86-64.so.2 -o OUT start.o unit.o -lc
  ```

  `rux/ccemit/start.s` calls C library `exit` with `main`'s result so buffered
  stdout is flushed before the process ends. `ccemit` permits direct calls to
  symbols that are not defined in the IR module; the linker resolves them.
  `printf` is rewritten by `pf.rux` to fixed-signature helper calls chosen from
  its format string (the lowering has no variadic calls yet); the helper
  definitions are lowered, removed and each call is renamed back to `@printf`,
  so `ccemit` emits a real variadic call with `%al` and the linker resolves
  libc `printf`.

## Fixups for current neighboring modules

Compatibility steps happen in the driver because the Rux modules it must call
do not handle them yet:

1. `rux/pp` emits `# line "file"` markers in its output, and `rux/ccast`'s
   lexer does not accept lines beginning with `#`. The driver strips lines
   starting with `#` before feeding the lowering. For local includes `pp` has
   already expanded the header, so only markers (and unresolved system include
   directives) are discarded.
2. `rux/ccsema/lower` refuses calls to functions that are declared but not
   defined in the translation unit, and does not accept `void` functions or
   parameters. So the driver prepends temporary stub definitions for
   `putchar`, `abs` and `exit` (unless the source defines them), rewrites a
   `void exit(...)` declaration to `int exit(...)`, lowers, and then removes
   the stub function bodies from the IR before `ccemit`. The calls remain as
   external `Call @putchar`, `Call @abs`, `Call @exit` instructions.
3. `rux/ccast`/`rux/ccsema` do not parse variadic declarations or calls yet, so
   `pf.rux` rewrites every `printf` call to a numbered `__rux_pf_N` call with a
   parameter list derived from the format string, a matching stub definition
   is prepended, and the variadic `printf` declaration is removed. After
   lowering, the stubs are dropped and the calls are renamed back to `@printf`.
4. The metadata for globals and strings is side-channel information that the
   plain lowering text does not print; `meta.rux` reproduces it from the same
   preprocessed unit and the driver puts it before the lowered functions.

What would be better from the neighboring modules:

- `rux/ccast`: ignore `# line` directives in its lexer (or provide a
  preprocessed-text input mode), so `pp` output can be piped to lowering
  directly.
- `rux/ccsema`: lower calls to declared/undefined functions as direct calls
  without requiring a definition in the unit (the Plan's Task 9
  `c_undeclared_library_function`), and support `void` returns/parameters,
  removing the stub/IR-filter step.
- `rux/pp`: optionally suppress line markers for this pipeline (optional; the
  current fixup handles them).

## Tests

`check.sh` compiles every `tests/*.c` at both `-O0` and `-O1` with
`ftlc-rux.sh` and with the FTLC reference binary (`FTLC_NOCACHE=1
/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base/build/stage2`), compares
exit status and stdout, prints `ccdriver: N passed, M failed` as the last line
and exits 1 on any failure:

```sh
RUL_LANG=/home/nhanjs/projects/rul-wt/ruxc-fast \
TMPDIR=/home/nhanjs/projects/ftlc-oc/_run/tmp-w-e2e \
sh rux/ccdriver/check.sh
```

The 22 programs (22 x 2 optimisation levels = 44 checks) cover return values, `#define`, local `#include` (macros
and a header function), arithmetic, branches, loops, calls/recursion,
pointers, switch, integer widths, `putchar`/`abs`/`exit` (including a
`void exit` declaration), globals, static locals, string literals,
`float`/`double`, more than six arguments, initializers and `printf` (including a
floating-point argument, which exercises `%al`), with stdout comparison.
