# ccfn-drop_uncalled_functions

FTLC 0.4.28's `drop_uncalled_functions` / `mark_reachable` (`src/ir/inline.cpp`):
static functions that nothing reaches are not emitted. Without it, a static or
`static inline` function that calls something never defined fails to link,
because the driver's synthetic main makes lowering emit every function.

It is a text filter over the IR, not an irlib pass, so that metadata lines and
vector notes pass through unchanged. `rux/ccdriver/ftlc-rux.sh` runs it twice:

| mode | input | when |
| --- | --- | --- |
| `raw` | `unit.meta` + `raw.ir` | every level, right after lowering |
| `fin` | `unit.fin.ir` | `-O1` and up, for functions inlining left uncalled |

A function is reached by a call, a `GlobalAddr`, a data relocation, its
function id (in code or in data bytes) or its name in inline assembly.

Differences from FTLC:

- Functions that are not static are always kept: the driver compiles one unit
  at a time, so another unit may call them.
- A unit with a `used` or `alias` attribute keeps every function.
- `fin` keeps every function that has an id, even if folding removed its last
  use, because folding can turn one id into an offset from another.

Tests: `rux/ccdriver/tests/621_uncalled_static.c`, `622_used_attribute.c`.
There is no `irpass-ref` comparison: this is a whole-module step.
