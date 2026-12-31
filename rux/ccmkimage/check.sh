#!/bin/sh
# check.sh: compares the Rux programs of this directory with FTLC's own tools. Usage: FTLC=/path/to/ftlc sh check.sh
#
#   FTLC is a built FTLC tree (build/mkimage, build/mkembed and src/), the reference. The original tools are run as built.
#   RUL_LANG is the Rux checkout (built: rux/build/ruxc). Scratch files go to $TMPDIR (set it to a private directory).
#
# mkimage: (1) FTLC's mkimage builds the image and its two files; mkimage --encode writes the same two files from that
# image and FTLC's build/gen/runtime_embed.cpp, byte for byte. (2) The error exits (usage 2, unsupported 3, unreadable image 1) and the rule that an unchanged file
# is not written. (3) Images that FTLC's mkimage did not build: ref/encode_ref.cpp, the encoder of src/tools/mkimage.cpp
# (verbatim) with file I/O, gives the reference for random images of several sizes.
#
# mkembed: see the end of this file.
here=$(cd "$(dirname "$0")" && pwd)
root=${RUL_LANG:?set RUL_LANG to the Rux checkout (rul-lang), built with bash rux/bootstrap.sh}
ftlc=${FTLC:?set FTLC to a built FTLC tree (build/mkimage)}
scratch=${TMPDIR:-/tmp}/ccmkimage-check.$$
mkdir -p "$scratch" || exit 1
trap 'rm -rf "$scratch"' EXIT
same=0
differ=0
ok() { same=$((same + 1)); }
bad() { differ=$((differ + 1)); echo "DIFFERENT $1"; }

timeout 900 "$root/rux/build/ruxc" "$here/mkimage.rux" "$scratch/mkimage" || { echo "FAIL build mkimage"; exit 1; }
timeout 300 g++ -std=c++20 -O2 -o "$scratch/encode_ref" "$here/ref/encode_ref.cpp" || { echo "FAIL build encode_ref"; exit 1; }

# (1) the image and the files of FTLC's mkimage, then ours
mkdir -p "$scratch/ref" "$scratch/mine" || exit 1
rte="$ftlc/build/gen/runtime_embed.cpp"
[ -f "$rte" ] || { echo "FAIL no $rte"; exit 1; }
(cd "$ftlc" && timeout 900 build/mkimage "$scratch/ref/libimage.bin" "$scratch/ref/libimage_embed.cpp") || { echo "FAIL reference mkimage"; exit 1; }
timeout 300 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/libimage_embed.cpp" "$rte" || bad "real image: exit $?"
for f in libimage_embed.cpp libimage_embed_literal.inc; do
  if cmp -s "$scratch/ref/$f" "$scratch/mine/$f"; then ok; else bad "real image: $f"; fi
done
# the same files, when they are already right: they are not written again
touch -d @946684800 "$scratch/mine/libimage_embed.cpp" "$scratch/mine/libimage_embed_literal.inc"
timeout 300 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/libimage_embed.cpp" "$rte" || bad "rerun: exit $?"
if [ "$(stat -c %Y "$scratch/mine/libimage_embed.cpp")" = 946684800 ] && [ "$(stat -c %Y "$scratch/mine/libimage_embed_literal.inc")" = 946684800 ]; then ok; else bad "rerun wrote an unchanged file"; fi
# a file with other text is written right
printf 'stale\n' > "$scratch/mine/libimage_embed.cpp"
timeout 300 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/libimage_embed.cpp" "$rte" || bad "stale: exit $?"
if cmp -s "$scratch/ref/libimage_embed.cpp" "$scratch/mine/libimage_embed.cpp"; then ok; else bad "stale file not replaced"; fi

# (2) the error exits
timeout 60 "$scratch/mkimage" > /dev/null 2>&1; [ $? = 2 ] && ok || bad "no arguments: not exit 2"
timeout 60 "$scratch/mkimage" "$scratch/ref/libimage.bin" "$scratch/x/libimage_embed.cpp" > /dev/null 2>&1; [ $? = 3 ] && [ ! -e "$scratch/x" ] && ok || bad "build mode: not exit 3 with nothing written"
timeout 60 "$scratch/mkimage" --encode "$scratch/nope.bin" "$scratch/mine/none.cpp" 1 > /dev/null 2>&1; [ $? = 1 ] && [ ! -e "$scratch/mine/none.cpp" ] && ok || bad "missing image: not exit 1"

timeout 60 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/none.cpp" > /dev/null 2>&1; [ $? = 2 ] && [ ! -e "$scratch/mine/none.cpp" ] && ok || bad "no layout: not exit 2"
timeout 60 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/none.cpp" 18446744073709551616 > /dev/null 2>&1; [ $? = 2 ] && [ ! -e "$scratch/mine/none.cpp" ] && ok || bad "layout of 65 bits: not exit 2"
timeout 60 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/none.cpp" "$here/check.sh" > /dev/null 2>&1; [ $? = 1 ] && [ ! -e "$scratch/mine/none.cpp" ] && ok || bad "no lib_source_hash: not exit 1"
timeout 60 "$scratch/mkimage" --encode "$rte" "$scratch/mine/none.cpp" "$rte" > /dev/null 2>&1; [ $? = 1 ] && [ ! -e "$scratch/mine/none.cpp" ] && ok || bad "not an image: not exit 1"

# (3) images that FTLC's mkimage did not build: random bytes of several sizes with layout hashes of several
# sizes given as numbers, and an embed name without .cpp
set -- 0 1 9 10 4294967296 9223372036854775807 9223372036854775808 18446744073709551615 9000634446197161544 10000000000000000000 99 1234567890123456789
for n in 0 1 2 7 100 4096 65535 65536 65537 131072 300000 1048576; do
  head -c "$n" /dev/urandom > "$scratch/img$n.bin"
  mkdir -p "$scratch/s$n" "$scratch/t$n"
  lay=$1; shift
  timeout 300 "$scratch/encode_ref" "$scratch/img$n.bin" "$scratch/s$n/emb.cpp" "$lay" || { echo "FAIL harness $n"; exit 1; }
  timeout 300 "$scratch/mkimage" --encode "$scratch/img$n.bin" "$scratch/t$n/emb.cpp" "$lay" || bad "size $n: exit $?"
  for f in emb.cpp emb_literal.inc; do
    if cmp -s "$scratch/s$n/$f" "$scratch/t$n/$f"; then ok; else bad "size $n: $f"; fi
  done
done
mkdir -p "$scratch/s-nocpp" "$scratch/t-nocpp"
timeout 300 "$scratch/encode_ref" "$scratch/img300000.bin" "$scratch/s-nocpp/emb" 7 || exit 1
timeout 300 "$scratch/mkimage" --encode "$scratch/img300000.bin" "$scratch/t-nocpp/emb" 7 || bad "no .cpp: exit $?"
for f in emb emb_literal.inc; do
  if cmp -s "$scratch/s-nocpp/$f" "$scratch/t-nocpp/$f"; then ok; else bad "no .cpp: $f"; fi
done

echo "mkimage: $same same, $differ different"
fails=$differ
same=0
differ=0

# mkembed: the reference is FTLC's mkembed (build/mkembed) and its build/rtmemo records, compared on the real source tree,
# on targets, on a synthetic tree with edge cases, and on synthetic records with a conflict (which we must refuse).
timeout 900 "$root/rux/build/ruxc" "$here/mkembed.rux" "$scratch/mkembed" || { echo "FAIL build mkembed"; exit 1; }
mk="$scratch/mkembed"
[ -x "$ftlc/build/mkembed" ] || { echo "FAIL no reference build/mkembed in $ftlc"; exit 1; }
rs="$ftlc/src"
mkdir -p "$scratch/mref" "$scratch/mmine" || exit 1
(cd "$rs" && find . -type f | sed 's|^\./||') > "$scratch/list.txt" || exit 1

# (1) the real tree, default target: runtime_embed.cpp and ftlc_src_digest.h
timeout 300 "$ftlc/build/mkembed" "$rs" "$scratch/mref" || { echo "FAIL reference mkembed"; exit 1; }
timeout 300 "$mk" "$rs" "$scratch/mmine" < "$scratch/list.txt" || bad "real tree: exit $?"
for f in runtime_embed.cpp ftlc_src_digest.h; do
  if cmp -s "$scratch/mref/$f" "$scratch/mmine/$f"; then ok; else bad "real tree: $f"; fi
done
# the same files, when they are already right: they are not written again
touch -d @946684800 "$scratch/mmine/runtime_embed.cpp" "$scratch/mmine/ftlc_src_digest.h"
timeout 300 "$mk" "$rs" "$scratch/mmine" < "$scratch/list.txt" || bad "rerun: exit $?"
if [ "$(stat -c %Y "$scratch/mmine/runtime_embed.cpp")" = 946684800 ] && [ "$(stat -c %Y "$scratch/mmine/ftlc_src_digest.h")" = 946684800 ]; then ok; else bad "rerun wrote an unchanged file"; fi
printf 'stale\n' > "$scratch/mmine/ftlc_src_digest.h"
timeout 300 "$mk" "$rs" "$scratch/mmine" < "$scratch/list.txt" || bad "stale: exit $?"
if cmp -s "$scratch/mref/ftlc_src_digest.h" "$scratch/mmine/ftlc_src_digest.h"; then ok; else bad "stale digest not replaced"; fi

# (2) targets: the reference and ours with the same ARCH-OS
for tgt in a64-macos x64-windows wasm32-wasi; do
  mkdir -p "$scratch/tr-$tgt" "$scratch/tm-$tgt"
  timeout 300 "$ftlc/build/mkembed" "$rs" "$scratch/tr-$tgt" "$tgt" || { echo "FAIL reference $tgt"; exit 1; }
  timeout 300 "$mk" "$rs" "$scratch/tm-$tgt" "$tgt" < "$scratch/list.txt" || bad "target $tgt: exit $?"
  for f in runtime_embed.cpp ftlc_src_digest.h; do
    if cmp -s "$scratch/tr-$tgt/$f" "$scratch/tm-$tgt/$f"; then ok; else bad "target $tgt: $f"; fi
  done
done

# (3) the --rtmemo records of build/rtmemo, when the reference tree has them
if [ -d "$ftlc/build/rtmemo" ]; then
  mkdir -p "$scratch/rr" "$scratch/rm" || exit 1
  (cd "$ftlc/build/rtmemo" && find . -type f | sed 's|^\./||') > "$scratch/recs.txt" || exit 1
  timeout 300 "$ftlc/build/mkembed" --rtmemo "$ftlc/build/rtmemo" "$scratch/rr" > "$scratch/rr.out" || { echo "FAIL reference rtmemo"; exit 1; }
  timeout 300 "$mk" --rtmemo "$ftlc/build/rtmemo" "$scratch/rm" < "$scratch/recs.txt" > "$scratch/rm.out" || bad "rtmemo real: exit $?"
  if cmp -s "$scratch/rr/rtmemo.inc" "$scratch/rm/rtmemo.inc"; then ok; else bad "rtmemo real: rtmemo.inc"; fi
  if cmp -s "$scratch/rr.out" "$scratch/rm.out"; then ok; else bad "rtmemo real: summary line"; fi
else
  echo "SKIP rtmemo real: no $ftlc/build/rtmemo"
fi

# (4) a synthetic tree: a file of the runtime with the edge cases of the comment stripper and the macro expander
syn="$scratch/synth"
rm -rf "$syn" && cp -r "$rs" "$syn" || exit 1
cat > "$syn/rt/runtime/zz_edge.c" <<'EDGE'
/* SPDX-License-Identifier: MIT */
// a line comment that continues \
on the next line, and not a comment after it
#define ZZ_ADD(a, b) ((a) + (b)) // a trailing comment
const char* zz_raw = R"FT(text // not a comment /* nor this */ "quoted")FT";
const char zz_q = '"';
const char* zz_s = "a \"quoted\" // not a comment";
int zz_sep = 1'000;
char zz_b = '\'';
/* a comment with
   a blank line

   and no notice */
//@shortest-powers
//@parse-powers
  //@parse-powers
//@parse-powers2
//@expand
#define ZZ_PAIR(x, y) \
  int zz_##x##y(void) { return (y) + 1; } \
  int zz_str_##x(void) { return sizeof(#x); }
ZZ_PAIR(a, 1)
ZZ_PAIR(b, 2)
int zz_sum(void) { return ZZ_ADD(1, 2); }
EDGE
printf 'zz_edge.c\n' >> "$syn/rt/runtime/order.txt"
(cd "$syn" && find . -type f | sed 's|^\./||') > "$scratch/synth.txt" || exit 1
for tgt in x64-linux a64-macos; do
  mkdir -p "$scratch/sr-$tgt" "$scratch/sm-$tgt"
  timeout 300 "$ftlc/build/mkembed" "$syn" "$scratch/sr-$tgt" "$tgt" || { echo "FAIL reference synthetic $tgt"; exit 1; }
  timeout 300 "$mk" "$syn" "$scratch/sm-$tgt" "$tgt" < "$scratch/synth.txt" || bad "synthetic $tgt: exit $?"
  for f in runtime_embed.cpp ftlc_src_digest.h; do
    if cmp -s "$scratch/sr-$tgt/$f" "$scratch/sm-$tgt/$f"; then ok; else bad "synthetic $tgt: $f"; fi
  done
done

# (5) errors: a part of order.txt that is missing, a GEN that does not exist, an unreadable SRC, and usage
badt="$scratch/synbad"
rm -rf "$badt" && cp -r "$syn" "$badt" || exit 1
printf 'no_such_part.c\n' >> "$badt/rt/runtime/order.txt"
mkdir -p "$scratch/bref" "$scratch/bmine"
(cd "$badt" && find . -type f | sed 's|^\./||') > "$scratch/bad.txt"
timeout 300 "$ftlc/build/mkembed" "$badt" "$scratch/bref" > /dev/null 2>&1; rc=$?
if [ "$rc" != 0 ]; then ok; else bad "reference accepts a missing part"; fi
timeout 300 "$mk" "$badt" "$scratch/bmine" < "$scratch/bad.txt" > /dev/null 2>&1; [ $? = 1 ] && ok || bad "missing part: not exit 1"
timeout 60 "$mk" "$rs" "$scratch/no-such-gen" < "$scratch/list.txt" > /dev/null 2>&1; [ $? = 1 ] && [ ! -e "$scratch/no-such-gen" ] && ok || bad "missing GEN: not exit 1 with nothing created"
timeout 60 "$mk" "$scratch/no-such-src" "$scratch/bmine" < /dev/null > /dev/null 2>&1; [ $? = 1 ] && ok || bad "missing SRC: not exit 1"
timeout 60 "$mk" < /dev/null > /dev/null 2>&1; [ $? = 2 ] && ok || bad "no arguments: not exit 2"
timeout 60 "$mk" a b c d < /dev/null > /dev/null 2>&1; [ $? = 2 ] && ok || bad "four arguments: not exit 2"

# (6) synthetic records: two codes of one key are left out (both count it); one name in two directories with the same
# content is fine; the same code name with two contents cannot be reproduced, so ours refuses it with exit 3
recs="$scratch/recs-syn"
rm -rf "$recs" && mkdir -p "$recs/sub" "$recs/sub2" || exit 1
python3 -I "$here/ref/make_records.py" "$recs" || exit 1
(cd "$recs" && find . -type f | sed 's|^\./||') > "$scratch/recs-syn.txt" || exit 1
mkdir -p "$scratch/cr" "$scratch/cm" || exit 1
timeout 60 "$ftlc/build/mkembed" --rtmemo "$recs" "$scratch/cr" > "$scratch/cr.out" || { echo "FAIL reference synthetic rtmemo"; exit 1; }
timeout 60 "$mk" --rtmemo "$recs" "$scratch/cm" < "$scratch/recs-syn.txt" > "$scratch/cm.out" || bad "synthetic rtmemo: exit $?"
if cmp -s "$scratch/cr/rtmemo.inc" "$scratch/cm/rtmemo.inc"; then ok; else bad "synthetic rtmemo: rtmemo.inc"; fi
if cmp -s "$scratch/cr.out" "$scratch/cm.out"; then ok; else bad "synthetic rtmemo: summary"; fi
printf 'other\n' > "$recs/sub2/aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa.11111111111111111111111111111111"
(cd "$recs" && find . -type f | sed 's|^\./||') > "$scratch/recs-conflict.txt"
timeout 60 "$mk" --rtmemo "$recs" "$scratch/cm" < "$scratch/recs-conflict.txt" > /dev/null 2>&1; [ $? = 3 ] && ok || bad "conflicting codes: not exit 3"

echo "mkembed: $same same, $differ different"
fails=$((fails + differ))
[ "$fails" -eq 0 ] || exit 1
