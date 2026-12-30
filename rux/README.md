# FTLC stages rewritten in Rux

Experimental rewrites of parts of this compiler as standalone programs in [Rux](https://github.com/nhanfu/rul-lang).
Nothing here is used by the FTLC build. The reference for each program is FTLC's own output.

| Directory | Program | Reference | State |
|---|---|---|---|
| `pp/` | the preprocessor (`ftlc -E`) | `ftlc -E`, byte for byte | most cases match; `pp/corpus/FINDINGS.md` lists what was found |
| `cclex/` | the lexer, printed as a token stream | `cclex/ref/dump.cpp`, which runs FTLC's lexer | floats, strings and most of FTLC's sources match |

The comparisons were made against FTLC 0.4.28 (commit `1786465`). Later versions may differ.

## Build and test

They need Linux x86_64 and a built Rux checkout (`bash rux/bootstrap.sh` there):

```sh
export RUL_LANG=/path/to/rul-lang
"$RUL_LANG"/rux/build/ruxc --lib=pp pp/pp.rux /tmp/pp
sh pp/check.sh /path/to/ftlc /tmp/pp
sh cclex/check.sh
```

`ftlc-pp.md` is the design note of the preprocessor.
