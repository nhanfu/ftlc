# return_in_registers: no register return is ever ported (input gap)

## Reproducer

`tests/st_01_discard_call.c` (also `st_02`..`st_06`, and the existing `rir_*.c` files): a function returning a
small struct in registers, e.g.

```c
struct P { int a; int b; };
struct P mkp(int x) { struct P r; r.a = x; r.b = x + 1; return r; }
int main(void) { mkp(3); return 0; }
```

## What FTLC does

FTLC changes the IR of these files (`irpass-ref return_in_registers F --before` differs from `--after`). The
port exits 3 on every one of them. All 12 changed inputs in the corpus come back unsupported, so the port's
transformation is never checked against FTLC.

## Why the port exits 3

The port needs each function's `ret_pieces` (the offset, memory type and sign of each returned piece) from the
full-format dump. `calls::npieces` finds no `ret_pieces` key, returns 0, and `reg_words` gives 0 words. The
port then fails at `rewrite_call` (the `n == 0` check) or at the own-function path (`load_pieces`/`reg_words`).

The dump has no `ret_pieces` or `arg_pieces` line for any struct-returning function. For example, `func mkp`
shows `reg_ret=1 sret_size=8 ret_align=4` and no piece list. The full-format printer in
`rux/ccir-ref/irpass_ref.cpp` (lines 488-493) prints `ret_pieces` when non-empty, so the reference binary
`/home/nhanjs/projects/ftlc-oc/_run/irpass-ref` (built Dec 30) is older than that source (Dec 31). It has no
`arg_pieces` string at all, which points to the same stale build.

## What would fix it

Rebuild `irpass-ref` from the current `rux/ccir-ref` source so the full format carries `ret_pieces`. Then re-run
`/tmp/cw-t4-work/run.sh return_in_registers`. The port's logic has not been checked against FTLC yet. It may still
differ once it runs. This worktree has no C compiler, so the rebuild was not done here.
