#!/bin/sh
# Makes the refusal inputs of the cases directory from c1_calls.in and c7_tables.in (made by mkcase.sh): each one is that
# input with one line added, changed or left out: an input that this program does not support yet (status 3), that is
# malformed (status 2), or that lacks a second dump (status 5). They are hand made: they test the refusals, not the listing,
# so they have no .expected file.
# usage: mkrefusals.sh   (after mkcase.sh c1_calls and mkcase.sh c7_tables)
set -e
cd "$(dirname "$0")/cases"
base=c1_calls.in
# the code after a jump table needs a second dump, which the input does not have
grep -v '^[RT] ' c7_tables.in > r1_nodump.in
printf '5\n' > r1_nodump.status
# a jump to an address of 64 bits, in the last function of the dump, sq
{ cat "$base"; printf 'D   4003f0:\tjmp    ffffffffffffff00 <sq+0x1>\n'; } > r2_bignum.in
printf '3\n' > r2_bignum.status
# a line with a tag that the format does not have
{ cat "$base"; printf 'X oops\n'; } > r3_badtag.in
printf '2\n' > r3_badtag.status
# an instruction of a second dump without the line with its addresses
{ cat "$base"; printf 'T   4003f0:\tret\n'; } > r4_nor.in
printf '2\n' > r4_nor.status
