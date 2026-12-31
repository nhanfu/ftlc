# ccast-braced-string-init

Severity: MEDIUM: silent wrong code

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccast-braced-string-init
/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh -o /tmp/port str.c && /tmp/port      # actual
FTLC_NOCACHE=1 /home/claude/r428/build/stage2 str.c -o /tmp/ref && /tmp/ref   # expected
```

## Expected (FTLC 0.4.28) and actual

```
expected: ab
actual:   (an empty or garbage string)
```
The same at file scope is refused with status 3, which is safe.

## Likely cause

ccast/initlist.rux / decl.rux: a string in braces for a char array (C11 6.7.9p14) is taken as the first element, a pointer cast to char. The tree is `InitList(Cast char(AddrOf Str))` where FTLC has `Str : array`.

The parser alone shows it too: `rux/ccast/tu.rux < FILE` against `ccparse-corpus/ref/dump.cpp` (`/home/claude/dt/bin/corpusd FILE`), on the text without the #include and printf lines.
