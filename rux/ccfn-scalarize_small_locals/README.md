# ccfn-scalarize_small_locals

FTLC 0.4.28's `scalarize_small_locals` (`src/ir/pipeline.cpp`). Its inliner
runs it on a callee with small local structs before measuring it, so that the
callee is judged by what is left after the structs are split.

Here it is a step before `ccfn-inline_calls`: `ccfn-expand_small_mem_copies`,
this program (the fields form of `irsroa.split`, on functions whose entry block
has a local of 5 to 256 bytes), `ccir-mem2reg`, `simplify` and dead code
elimination.

Differences from FTLC:

- It runs on every such function, not only on inline candidates above the
  inline limit, so a function a little over 400 instructions can drop under the
  limit and be inlined where FTLC would not.
- Small copies are expanded even when their field types are unknown.

`irpass-ref` cannot run this pass alone. `tests/01_struct_callee.c` is a callee
FTLC inlines and the port did not before; `ccdriver/tests/625_small_struct_locals.c`
checks the struct shapes against FTLC's output.
