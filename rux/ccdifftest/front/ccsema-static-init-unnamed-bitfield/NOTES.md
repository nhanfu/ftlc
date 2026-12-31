# ccsema-static-init-unnamed-bitfield

Severity: HIGH: silent wrong data

## Command

```sh
export RUL_LANG=/home/claude/nhanfu/rul-lang; export TMPDIR=/tmp
cd /home/claude/difftest/front/ccsema-static-init-unnamed-bitfield
/home/claude/ftlc/rux/ccdriver/ftlc-rux.sh -o /tmp/port bf.c && /tmp/port      # actual
FTLC_NOCACHE=1 /home/claude/r428/build/stage2 bf.c -o /tmp/ref && /tmp/ref   # expected
```

## Expected (FTLC 0.4.28) and actual

```
expected: 5 300  5 300
          5 300  5 300
actual:   4 0  5 0
          5 300  5 300
```
Local initializers are right; static and global ones lose the field after an unnamed bit-field and can damage the one before it.

## Likely cause

ccsema/lower_init.rux (static data path): the unnamed bit-field is a layout marker in the field table, and this path seems to use the logical initializer index as the physical field index. cty::ty_field_named_idx (ccast/cty.rux:324) maps one to the other.

The parser alone shows it too: `rux/ccast/tu.rux < FILE` against `ccparse-corpus/ref/dump.cpp` (`/home/claude/dt/bin/corpusd FILE`), on the text without the #include and printf lines.
