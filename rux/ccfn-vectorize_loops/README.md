# ccfn-vectorize_loops

Same program as `rux/ccfn-vectorize/vectorize.rux` (both pass names run
`vectorize_loops` in FTLC).  See that folder's README.

## Element-wise loops in vectorize_loops.rux

Handled: copy, add, sub, mul (16 and 32 bit), and, or, xor and shifts by a
constant (32 and 64 bit) over 8, 16, 32 and 64 bit lanes, with invariant
operands and overlap guards for pointer operands.  Byte and word invariants are
splatted as their 32-bit repeat, as FTLC does.

Fills of 8, 16 and 64 bit lanes go through the same form.  Sum, and, or and
xor reductions over 32 and 64 bit lanes are carried in one accumulator per
unrolled copy and folded after the vector loop.

Over 32 bit lanes, compares and selects (with absolute value, min and max
forms), signed and unsigned min and max reductions, conditional sums and counts
are handled too.

Not ported: loops with branches left in the body (masked loads and stores),
widening or narrowing lanes (including counts and sums over bytes), unsigned
element-wise compares, inductions stored as values, 64-bit multiply, and FTLC's
other vectorizers (16 bit dot, SAD, search, interleave, byte rows, fill
alignment, nest collapsing).

The driver has no `ccfn-hoist_loop_invariants` step, so most loops over global
arrays reach this pass with their address still inside the body and stay
scalar.  To run the test vectorized, add the step before `ccfn-vectorize_loops`
through `FTLC_RUX_PASSES`.
