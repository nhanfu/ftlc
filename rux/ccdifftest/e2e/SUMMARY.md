# End-to-end differential test of rux/ccdriver against FTLC 0.4.28

Tested: branch rux-port, commit 5cc44b8. Every repro was checked again on the unmodified clone (verify.out; run verify.sh to repeat).
None of these is in the *BUGS.md files. Two are touched on in a README as limits, but not as wrong results: packed structs (ccsema/README.md:178, "Not done") and the 64-bit volatile access (ccemit/README.md:130).

## Miscompiles (wrong result, no message)

- 01-struct-arg-not-copied: HIGH (silent miscompile, all levels); lowering (rux/ccsema)
- 02-fold-constant-branches-stale-map: HIGH (silent miscompile, -O1 and up); pass ccfn-fold_constant_branches (3rd pass; passes 1-2 alone are right)
- 03-zext-of-i32-elided: HIGH (silent miscompile, -O1 and up); ccemit --regalloc
- 04-sub-int32min-as-lea: MEDIUM (silent miscompile, -O1 and up, one constant); ccemit --regalloc, and ccasm accepts the bad text
- 05-volatile-pointer-8-byte-store: HIGH (memory corruption, all levels); lowering loses the width, ccemit always uses 8 bytes
- 06-volatile-double: HIGH (silent miscompile, all levels; -O0 and -O1 give different wrong results); lowering (rux/ccsema)
- 07-minus-on-narrow-constant: MEDIUM (silent miscompile, all levels); parser (rux/ccast), constant folding
- 08-bitfield-promotion: MEDIUM (silent miscompile, all levels); type checker (rux/ccast)
- 09-bool-bitfield-sign: MEDIUM (silent miscompile, all levels); lowering (rux/ccsema)
- 10-static-init-cast-of-float-expr: MEDIUM (silent wrong data, all levels); driver metadata (rux/ccdriver/meta.rux)
- 11-vla-sizeof: MEDIUM (silent wrong value, all levels); parser (rux/ccast)
- 12-packed-ignored: MEDIUM (silent wrong layout, all levels); predefined macros of the preprocessor stage

## Refusals (driver status 3) not listed before, LOW (refusals/)

- func-name: `__func__`
- stmt-expr: GNU statement expression `({ ... })`
- case-range: `case 0 ... 9:`
- clzl-of-int: `__builtin_clzl(x)` with a volatile int x ("lowering refused construct Var x"); a plain int works
- sizeof-anon-struct: `sizeof(struct { ... })`

`__builtin_popcount` and `__builtin_bswap32` are refused too; that is the listed "compiler builtins are not declared".

## Counts

Random programs, each built with the reference and with ftlc-rux.sh at -O0 and -O1 (-O2 on every 10th; the driver runs the
same passes for -O1, -O2 and -O3). The reference level rotated over -O0, -O1, -O2.

| Phase | Compared | Same | Different | Refused |
|---|---|---|---|---|
| Port as it is | 2966 | 2930 | 36 | 0 |
| Private copy with fixes for 01, 02, 07 (later also 03) | 4083 | 4079 | 4 | 0 |
| Private copy with fixes for 01-04, 07 | 17146 | 17146 | 0 | 0 |
| Total | 24195 | 24155 | 40 | 0 |

- The 36 differences are bugs 01, 02, 07 and 08. In the second phase three runs show bugs 03 and 04. The fourth (seed 20688) was
  a generator fault: the order of evaluation of call arguments was unspecified. It is fixed, and is not a port bug.
- From the second phase on, the generator avoided bug 08 (GEN_AVOID=bf), which is not fixed in the copy.
- Left out of the table: 31 programs with undefined behaviour (signed `<<=`, fixed in the generator) and 12 where Clang and FTLC differ.
  7 of those 12 were built with GCC too: GCC agreed with FTLC at every level. The others were not looked at.
- About 80 programs of one aborted run are not counted: the generator used statement expressions, which the port refuses.
- Hand-written probes: 155 single-file (probes/) and 13 two-file programs. They gave bugs 05, 06, 09-12 and the refusals. Two-file: only the listed fault
  "small struct returns across translation units" failed. probes/tailrec.c crashes at -O0 only by stack use (100000 frames), not counted as a bug.
- rux/ccdriver/check.sh: 330 passed, 0 failed. rux/cctests/run.sh: 218 passing builds, 6 listed failures, 0 unlisted.
  Both give the same numbers with the tried fixes.

Not covered by the random programs: volatile, VLA, long double, setjmp, several files, -O3.

## Files

- NN-name/repro.c, NOTES.md; refusals/*.c; verify.sh, verify.out
- tried-fixes.patch: the changes of the private copy for 01, 02, 03, 04, 07 (for information, not reviewed; paths start at orig-rux/ and ftlc/rux/)
- gen/: gen.py SEED (generator), fuzz.py FIRST COUNT WORKERS SECONDS, reduce.py IN OUT rux0|rux1 SECONDS, probe.py, multifile.py.
  Paths in lib.py are those of this machine; FTLC_RUX and FTLC_REF override them. GEN_AVOID=neg,bf goes round known bugs, GEN_SCALE=4 makes larger programs.
