# eliminate_dead_code: unresolved differences

## Pure/Const calls on the plain format (input format limit)

Minimal C:

```c
__attribute__((pure)) int ext_pure(int);
int f(int a) { int r = ext_pure(a); return a; }
int main(void) { return f(3); }
```

- FTLC (`irpass-ref eliminate_dead_code --after`): the call and `r` are removed (`pure_call`, src/ir/util.h).
- Port on the plain format (cmp.sh without `FULL=1`): the call is kept. The plain format prints no `callee_attrs`,
  so the port sees an impure call. Its header documents this.
- Port on the full format (`IRREF_FULL=1` input, which the standard command uses): matches FTLC.
- Cause: the information is absent from the input, not from the pass logic. Fixing it needs the plain printer to
  print callee attributes, which would change every other port's input. That is outside this pass.
- Plain-format compare: 6 diffs out of 74 (the st_ tests with pure callees). All other files match.
- Ruled out: the pass logic (full-format compare is diff=0 on the same files).
