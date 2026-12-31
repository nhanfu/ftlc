# ccast-tree-shape

Severity: LOW: dump only

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-tree-shape
/home/claude/dt/bin/corpusd in.c   # expected (reference built from ref/, one binary for all harnesses)
$RUL_LANG/rux/build/ruxc --lib=/home/claude/ftlc/rux /home/claude/ftlc/rux/ccast/tu.rux /tmp/tu
/tmp/tu < in.c   # actual
```

## Expected (FTLC 0.4.28) and actual

Same meaning, different tree (except `sizeof(function)`, 1 in FTLC and 8 here):

- `1 || 1`, `1 && 1`, `1 ? 2 : 3` are folded by the port, FTLC keeps the node (ccast/README.md says `&&` and `||` are not folded)
- `+1` and a compound assignment lose the redundant Cast node
- `!p` compares `Cast : ulong` with a ulong 0
- a function name prints `Int N : ptr`, not `FuncRef : func`
- `case 1: case 2: s` nests the second case in a Block
- `7 / -2` is not folded (documented); a static initializer `static int n = 7 / -2;` is refused
- a gap in an initializer prints `Hole`, not `InitList : void`

## Likely cause

ccast/expr.rux:459 (logical), :1966 (Cond), :1732 (plus), ccast/stmt.rux:221 (case).
