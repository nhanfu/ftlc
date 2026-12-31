# cca64: FTLC's AArch64 back end in Rux

Claimed by a cloud agent (branch `claude/ftlc-port-cloud-a64`), 2026-12-31. Work in progress.

- Ports: `src/arch/a64/` (`codegen.cpp` and its headers), starting with the `-O0` value assignment.
- Writes only under `rux/cca64/`. `rux/irlib` is used read-only.
- Reference: the assembly that FTLC itself prints for the `a64-linux` target.
