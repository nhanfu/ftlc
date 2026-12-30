#!/bin/sh
# Makes the refusal inputs of the cases directory from c1_calls.in (made by mkcase.sh): each one is that input with one
# line added or changed, the kind of input that FTLC's listing can show but this program does not support yet (status
# 3), or that is malformed (status 2). They are hand made: they test the refusals, not the listing, so they have no
# .expected file.
# usage: mkrefusals.sh   (run it in the tests directory, after mkcase.sh c1_calls)
set -e
cd "$(dirname "$0")/cases"
base=c1_calls.in
# an indirect jump (a jump through a register) in the last function of the dump, sq
{ cat "$base"; printf 'D   4003f0:\tjmp    *%%rax\n'; } > r1_indirect.in
printf '3\n' > r1_indirect.status
# a 64 bit operand: 16 hexadecimal digits with the top digit 8 or more
{ cat "$base"; printf 'D   4003f0:\tmovabs $0xffffffffffffffff,%%rax\n'; } > r2_bignum.in
printf '3\n' > r2_bignum.status
# a line with a tag that the format does not have
{ cat "$base"; printf 'X oops\n'; } > r3_badtag.in
printf '2\n' > r3_badtag.status
