# FTLC lowering-only reference

`lower-ref` prints the IR that FTLC 0.4.28's lowering produces for one C file,
before any optimisation pass, in the text format of FTLC's `ir/print.cpp`
(`print(const Function&, FILE*)`, used unchanged).  It is the reference for the
lowering stages of the Rux port (`rux/ccsema/PLAN.md`, Task 0b and Task 1 on).

It is built like `rux/ccir-ref/irpass_ref.cpp`: FTLC's unity source list is
included unchanged, `ir/pipeline.cpp`'s `optimize()` is renamed, and this
harness defines `Ftl::IR::optimize()`.  The driver calls `IR::optimize` right
after `IR::lower` (`driver/main.cpp:3293`), so the replacement prints the
module and calls `exit(0)`.  No pass runs and no preparation (`compact_ids`,
RPO, dominators) runs first, so the ids and block numbers are the ones lowering
assigned.  The FTLC tree is read only:

```
/tmp/claude-1000/s/215139395683/scratchpad/ftlc-base
```

## Build

The coordinator builds this; nothing here has been compiled yet.

```sh
sh rux/ccir-ref/lower-ref/build.sh
# or explicitly:
sh rux/ccir-ref/lower-ref/build.sh /path/to/ftlc-0.4.28 /path/to/lower-ref
```

`FTLC_SRC` and `LOWER_REF_OUT` can be set instead of the arguments.  The default
output is `../../../../_run/lower-ref` relative to this directory, which is the
same `_run` folder `irpass_ref` uses.  The build needs several GB of memory (see
the note in `rux/ccir-ref/README.md`); run one build at a time.

## Use

```sh
lower-ref <source.c> [--all] [FTLC options...]
lower-ref --help
```

- Output is FTLC's `print()` text on stdout, one `func ... { ... }` per
  function, with no marker lines.
- `-O0` is passed to FTLC before the user's options, so a later `-O` on the
  command line replaces it (the driver keeps the last `-O`).  Lowering reads the
  level (`driver/main.cpp:3217-3218`: `lifetime_marks`, `call_scan`), so `-O0`
  is the default that matches `--emit-ir -O0`.
- `--all` prints every function in the module, runtime and library functions
  included.  Without it, only functions with `is_runtime == false` or
  `user_body == true` are printed.  `is_runtime` comes from the runtime and
  library sources (`lower.cpp:695`, `Func::runtime`); `user_body` is set for a
  user function that overrides a runtime one (`lower.cpp:1075`, from
  `Func::user_def`, `parse_decls.cpp:6743`).  Plain user functions have both
  flags false, so they are printed.  Functions without blocks are never printed.
- Options that change the driver's output mode (`-E`, `-c`, `-S`,
  `-fsyntax-only`, `-M*`, `-o`, `--version`) are rejected.  `--emit-ir` is added
  by the tool.

Exit status: `0` success; `1` FTLC diagnostic error (the tool calls
`diag_finish()`, as the driver does before `optimize`); `2` bad usage; `3`
unsupported option or environment error.  On status `2` and `3` nothing is
written to stdout.

## What is printed, and what is not

- Lowering is demand driven.  `Lowerer::run` (`lower.cpp:363-`) lowers `main`
  and the roots, then the callees they reach (`reach()`, `lower.cpp:445-459`).
  So a user function that `main` never calls is not in the module at all, with
  or without `--all`.  When the file has no `main`, the driver makes every user
  function a root (`driver/main.cpp:3201-3203`), so all of
  them are lowered.
- Undefined functions (declarations without a body) are not in `m.funcs`; the
  driver reports them after `optimize`.  This tool exits before that report, so
  a call to an undefined function prints IR and no link error.
- The driver's own `IR::print(mod, stdout)` (`driver/main.cpp:3312`) has no
  filter, so `--emit-ir` prints every function in the module.  This tool's
  default filter is the only difference between the two outputs.

## Do `--emit-ir` outputs include runtime functions for a small C file?

Answer from reading the driver and `ir/lower.cpp`, checked against the built tool (`_run/lower-ref`) on `tests/runtime_call.c` and `tests/unused.c`.

- Yes, when the lowered code reaches a runtime or library function.
  `driver/main.cpp:3312` prints `mod` without any filter, and `mod.funcs` holds
  every function `reach()` found from `main`.  A file that calls `printf` or
  `malloc` therefore gets their IR in `--emit-ir` output, and this tool's default
  leaves them out.  Checked: for `tests/runtime_call.c` the built tool prints only
  `main`.  Its `printf` call is lowered inline to `Call @__ftl_put_i32` and
  `Call @__ftl_put_char`, so no `printf` function appears.  The `__ftl_` helpers
  are calls, not printed functions.  The coordinator's build filters them.
- For `int main(void) { return 1 + 2; }`, reading `lower.cpp` shows no call
  emitted for the return expression, so no runtime function should be reached.
  I did not trace every helper that lowering might insert (for example for
  stack protection, traps or sanitizers); the snapshot `tests/expected/sum.ir`
  shows only `main`.

## Tests

`tests/*.c` are small inputs:

- `sum.c`: `return 1 + 2;` (the Task 1 input).
- `call.c`: a static helper called from `main`.
- `unused.c`: a static function `main` never calls; it should be absent from the output (see above).
- `branch_loop.c`: `for`, `if` and `else`.
- `runtime_call.c`: calls `printf`; `printf` should be absent from the default output.

`check.sh` lowers each input with the default options and compares it with
`tests/expected/<name>.ir`.  It also checks that `--all` prints at least as many
functions, that `main` is printed, that `printf` is absent from the default
output of `runtime_call.c`, and the exit statuses of the usage errors.  The
snapshots are produced by the tool itself: after the first build, run
`REGEN=1 sh rux/ccir-ref/lower-ref/check.sh <binary>` and read each snapshot
before committing it.

```sh
sh rux/ccir-ref/lower-ref/check.sh [path/to/lower-ref]
```

Status: the snapshots under `tests/expected/` were made with the built tool and
`REGEN=1`; `check.sh` then reported 5 snapshots same, 0 failed.
