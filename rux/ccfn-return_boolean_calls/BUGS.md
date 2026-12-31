# return_boolean_calls: known difference

## Reproducer

`tests/st_25_bool_load.c`:

```c
_Bool flag;
int f(int n) {
  if (n <= 0) return flag;
  if (f(n - 1)) return 1;
  return 0;
}
int main(void) { return f(3); }
```

## What FTLC does

FTLC's `is_boolean` (src/ir/simplify.cpp) treats a `Load` of I8 memory with result type I32 and the
`boolean` flag set (a C `_Bool` load) as boolean. Every return of `f` yields a boolean, so the self-call
sites are rewritten: `return flag` stays and the `if (f(n-1))` branch becomes a direct `Ret` of the call.
FTLC's `--after` differs from `--before`.

## What the port does

The port's `is_bool` has no `Load` case, so the `return flag` path is not boolean. `yields_bool` fails, the
function is skipped, and the port prints the input unchanged. Diff: FTLC changed the IR, the port did not.

## Why it is not fixed

The boolean flag is not visible to the port. `rux/irlib/ir.rux` reads the full format's `; boolean=1`
comment on a load line as trailing text and stores no flag. The plain format prints `Load.i8` the same way
for a `_Bool` load and for an `unsigned char` load (FTLC leaves the `unsigned char` version unchanged), so
treating every `Load.i8` of I32 as boolean would wrongly transform `unsigned char` returns. The fix needs the
irlib reader to keep the `boolean` flag on load instructions (a change in `rux/irlib`, which this pass does
not own).
