# thread_constant_branches: unsupported input (coverage gap, not a wrong output)

## Reproducer

`tests/st_01_outside_use_i32.c`:

```c
int g(int a, int b) {
    int x = a ? 1 : 0;
    int y = b * 3;
    if (x)
        return y + 1;
    return y - b;
}
int main(void) { return g(3, 4); }
```

`y` is computed in the join block `b` that tests `x`, and it is used by the successor blocks. The port exits
with code 3 (unsupported) on this input.

## What FTLC does

FTLC threads the join block into predecessor `p`. Any value of `b` used outside `b` (here `y`, of type I32) is
repaired: `b` and `p` store the value into a fresh 8-byte alloca in the entry block, every outside use gets a
load from that slot, and then `promote_allocas` (mem2reg) turns the slots back into SSA values. FTLC's
`--after` differs from `--before`.

## What the port does

`rux/ccfn-thread_constant_branches/thread_constant_branches.rux` skips the repair path: it exits 3 when an outside
use has type I32, I64 or F64 (the header comment lists this). Outputs are never wrong: the port either matches
FTLC or refuses the input. Other repairable-type cases (for example, an I8 outside use, where FTLC skips the
block) match FTLC.

## Why it is not fixed

The repair needs mem2reg. The Rux tree has it only as a separate program, `rux/ccir-mem2reg/ccir-mem2reg.rux`
(about 3,600 lines, with its own `promote_allocas_impl`). `rux/irlib` has no promotion pass, and this pass does
not own `irlib` or the other ccfn ports. Porting the repair path would mean either porting mem2reg into this
program or calling it from a shared module. Neither is a small change, so it is left as a known gap.

Other inputs that hit the same exit 3 (FTLC changes them, the port refuses them) include `tests/04_join_store.c`,
`tests/05_join_loop.c`, `tests/06_join_bool.c` and `tests/st_11`, `st_13`, `st_16`, `st_17`, `st_18`, `st_19`,
`st_27`, `st_29`, `st_31`, `st_32`, `st_33`. I confirmed the outside-use cause for `st_18` and `04_join_store`
by reading their IR. The others were not checked one by one.
