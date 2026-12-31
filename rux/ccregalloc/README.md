# ccregalloc: porting FTLC's register allocator into `ccemit`

FTLC reference: version 0.4.28, `src/backend/regalloc.cpp`, `regalloc.h`,
`funcalloc.h`, `liveness.h` (read only). The Rux emitter lives in
`rux/ccemit`; this directory holds the ported allocator pieces.

## Baseline measurement (before the port)

`BENCH_ROUNDS=10 sh rux/ccdriver/bench/run.sh` (ms per run, x86-64 Linux):

| program | Rux -O0 | Rux -O1 | FTLC -O2 | Rux -O1 / FTLC |
|---|---:|---:|---:|---:|
| fib     | 139.76 | 63.10 | 8.92 | 7.1x |
| loops   | 30.85 | 10.47 | 9.66 | 1.08x |
| matmul  | 70.99 | 10.15 | 4.33 | 2.34x |
| sieve   | 44.53 | 12.29 | 8.64 | 1.42x |
| total   | 286.13 | 96.01 | 31.55 | 3.04x |

The current Rux allocator (`ccemit/parts/regalloc.rux`, `parts/liveness.rux`)
is a single-interval linear scan over 8 registers (`rbx`, `r12`-`r15`,
`r8`-`r10`). It records one contiguous `[start, end]` interval per integer
value, expands it over every block in the block-level liveness sets, and picks
registers with one phi hint. It does not build FTLC's multi-range intervals,
copy hints/weights, loop depths, union groups, splitting, or cost-based
eviction.

## Where the time goes

The gap is **not mainly register allocation**. The hot loops of all four
benchmarks have zero stack spills at `-O1` (no `(%rbp)` accesses inside any
loop; the only stack traffic is the frame, callee saves and the incoming
parameter save). Register allocation accounts for extra `movq` moves and for
the loop-carried phi copies, but those are a small fraction of the gap.

Counts in the generated assembly (static instruction counts, including
metadata directives) show what Rux emits that FTLC does not:

| instruction / family | fib Rux / FTLC | loops Rux / FTLC | matmul Rux / FTLC | sieve Rux / FTLC |
|---|---:|---:|---:|---:|
| `movq` (mostly reg-reg copies) | 32 / 91 | 33 / 9 | 21 / 3 | 22 / 4 |
| unconditional `jmp` | 6 / 18 | 12 / 3 | 14 / 0 | 10 / 0 |
| `movslq` | 0 / 0 | 0 / 0 | 5 / 0 | 2 / 0 |
| `vpaddd` + `vpmulld` + `vpand` + `vmovdqu` + `vpbroadcastd` | 0 / 0 | 0 / 0 | 0 / 230 | 0 / 3 |
| `pushq`/`movq %rsp,%rbp`/`leave`/`subq $frame,%rsp` | frame | frame | frame | frame |

What FTLC emits that Rux `-O1` has no counterpart for:

- **AVX2 vector loops.** `matmul` in FTLC is vectorized (`vmovdqu`,
  `vpbroadcastd`, `vpmulld`, `vpaddd`, `vpand`, `vpxor`), 8 ints per
  instruction; Rux is scalar `imull`/`leal`/`movl`. `sieve`'s clear loop is
  `vpxor` + `vmovdqu` in FTLC and a scalar byte loop in Rux.
- **Inlining / recursive unrolling / constant folding of calls.** FTLC's
  `fib` has the recursive call tree expanded (and main's four calls folded
  into one call plus a scaling add); Rux keeps the recursive `call fib` and
  the tail-recursion loop. This dominates the 7x `fib` ratio.
- **If-conversion.** FTLC turns the `loops` inner branches into `cmovel`/
  `cmovgl` and uses a single `movzbl`/`xorl` path; Rux emits separate basic
  blocks with branches and a duplicate `And %105, 3` computation.
- **Direct byte/test forms and indexed addressing.** FTLC has `cmpb
  $0,composite(...)`, `movzbl %dil`, `imulq`, and `leaq 1(%r9), %r9` with
  the loop bound in 64 bits; Rux emits `movslq`, `movzbq` + `movl` zero
  extension, `movq` phi copies between blocks, and an explicit `cmpl`
  against a zeroed register.
- **No frame pointer / no redundant jumps.** FTLC omits `%rbp` in leaf
  functions and falls through between blocks; Rux always emits
  `pushq %rbp; movq %rsp,%rbp; ...; leave`, materializes a fresh `jmp` after
  every conditional branch even when the target is the next block, and moves
  each phi operand in predecessor edges.
- **Scalar compare-branch and test fusion.** Rux fuses the compare into the
  branch (`cmpl; jl`), but still emits the explicit jump over the fallthrough
  block; FTLC orients the conditional branch with fallthrough.

Rux `-O1` *does* have fewer raw instructions in `fib` than FTLC's unrolled
version, but each Rux recursion step still pays a real `call fib` plus block
copies; FTLC's unrolled tree is why its dynamic instruction count is far
lower.

Conclusion: the main causes are backend/IR optimizations outside the
allocator (vectorization, inline/unroll, if-conversion) plus redundant
branches and phi-move copies. Inside `ccemit`/`ccregalloc` we can still fix a
real part of the measured difference: FTLC-style interval/copy-hint
allocation (to remove register moves and improve hot-value retention) and
fallthrough branch layout (to remove the unconditional `jmp`s).

## Port plan (piece by piece)

1. Port range/interval primitives from `regalloc.h`/`regalloc.cpp`:
   normalized multi-range intervals, `ranges_cover`, `split_ranges`,
   `overlap`, and weight-per-length costs.
2. Port FTLC's interval construction and linear-scan core: backward interval
   building from block liveness, multi-range holes, active/inactive
   allocation, def/use copy hints, phi groups, loop-depth weights, and
   cost-based eviction.
3. Integrate into `ccemit --regalloc` and keep the old single-range path as
   fallback while port pieces land.
4. Remove redundant `jmp`s by orienting branches to the fallthrough block.

Each piece is committed only after both `rux/ccemit/check.sh` and
`rux/ccdriver/check.sh` pass.


## Ported so far

- `rux/ccregalloc/hints.rux`: FTLC-style def hints for two-address instructions
  (`Copy`, `Add`, `Sub`, `Mul`, bitwise, shifts, unary, casts), packed
  forward/reverse phi copy hints (up to three each), and the physical-register
  pool lookup. `rux/ccemit/parts/regalloc.rux` uses them for both phi-dest and
  phi-source coalescing plus the two-address operand hints.
- `rux/ccemit/parts/liveness.rux`: the block-liveness expansion now follows
  FTLC's live-in/live-out split: live-in extends a range back to the block
  start and live-out extends it to the block end, instead of stretching both
  ends for every block in the in/out sets. This stops a value defined mid-block
  from being live from the block start, lets def hints coalesce in-place, and
  removes many loop-carried moves.
- `rux/ccemit/parts/branch.rux`: branches now fall through to the next emitted
  block instead of emitting an unconditional `jmp`, and `CondBr` is oriented
  with the inverted condition when only the taken target falls through.
  `ccemit`'s output helpers were factored in `parts/out.rux`, and the per-op
  validator in `parts/scan.rux` was compacted (valid-IR behaviour is
  unchanged; the proof-slice capacity was the constraint that forced the trim).

Measured after the port (`BENCH_ROUNDS=10`, same machine; FTLC reference 8.79 /
9.33 / 4.33 / 9.02 ms):

| program | Rux -O0 | Rux -O1 | FTLC -O2 |
|---|---:|---:|---:|
| fib     | 128.19 | 51.53 | 8.79 |
| loops   | 27.87 | 9.80 | 9.33 |
| matmul  | 67.07 | 9.58 | 4.33 |
| sieve   | 34.24 | 9.41 | 9.02 |
| total   | 257.37 | 80.32 | 31.47 |

Static register-move (`movq %reg,%reg`) counts before -> after:
`fib` 32 -> 32, `loops` 33 -> 21, `matmul` 21 -> 20, `sieve` 22 -> 20.
`loops` also dropped from 12 to 6 unconditional `jmp`s with the fallthrough
layout. The `fib`/`matmul`/`sieve` remaining gaps are still dominated by the
missing IR optimizations described above (inlining/unrolling and AVX2
vectorization), not by allocation.

## Still missing from the FTLC port

- **Multi-range live intervals with holes and inactive ranges.** Rux still
  keeps one contiguous `[start, end]` interval per integer value. This is the
  largest remaining allocator gap: values live on mutually exclusive branch
  arms still span the whole region and keep arm results from sharing the phi
  register (the remaining `movq` before the `loops` branch join).
- **Live-range splitting** at loop headers, cold regions and frame boundaries,
  including dormant parts, `from_def` store placement, and moved/spilled webs.
- **Spill cost and loop weights.** Eviction is still longest-interval-end;
  FTLC orders by loop-depth-weighted uses, spill cost, weight per length and
  caller/callee save cost (`preserved_cost`), with recolouring.
- **Coalescing groups / union-find over phi webs**, webs joined at spills, and
  copy-cycle breaking. The current hints are per-value slots, not groups.
- **Rematerialization** of cheap constants/loads, and reload/def-slot
  placement for spilled values.
- **Fixed points / reserved registers and the full register file.** Rux uses
  8 GPRs (`rbx,r12-r15,r8-r10`) with `rax,rcx,rdx,rsi,rdi,r11` reserved for
  fixed instruction and ABI roles; FTLC allocates 14 GPRs with fixed-point
  constraints and can omit the frame pointer.
- **Floating-point register allocation.** Rux still keeps `f32`/`f64` values
  in stack slots; FTLC allocates `xmm0`-`xmm15`.
