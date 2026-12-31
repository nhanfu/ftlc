# Differential tests of the Rux port against FTLC 0.4.28

Tested: `rux-port` at 5cc44b8. Commits merged into `rux-port` later were not tested.

- `front/SUMMARY.md`: 21 differences in the front-end and tool ports, one reproducer directory each.
- `e2e/SUMMARY.md`: 12 silent miscompiles and 5 refusals through `ccdriver`, one reproducer each, the random program
  generator and `tried-fixes.patch` (unreviewed, not applied).
- `passes/MISMATCHES.md`: per-pass comparison, unfinished and not triaged.

Scripts hold paths of the cloud machine; adjust them before running.

## Building the reference without GCC 14

Clang 18 builds FTLC from a copy of the source after two edits: replace `Pair{` with `std::pair{`, and replace each
`[..](this auto& name, ..)` lambda with `FtlY{} % [..](const auto& name, ..)`. Then add `-include rux/ccdifftest/y.h`
and use `ulimit -s unlimited`.
