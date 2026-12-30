#!/bin/sh
# check.sh: compares the Rux programs of this directory with FTLC's own tools. Usage: FTLC=/path/to/ftlc sh check.sh
#
#   FTLC is a built FTLC tree (build/mkimage, build/mkembed and src/), the reference. The original tools are run as built.
#   RUL_LANG is the Rux checkout (built: rux/build/ruxc). Scratch files go to $TMPDIR (set it to a private directory).
#
# mkimage: (1) FTLC's mkimage builds the image and its two files; mkimage --encode writes the same two files from that
# image, byte for byte. (2) The error exits (usage 2, unsupported 3, unreadable image 1) and the rule that an unchanged file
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
(cd "$ftlc" && timeout 900 build/mkimage "$scratch/ref/libimage.bin" "$scratch/ref/libimage_embed.cpp") || { echo "FAIL reference mkimage"; exit 1; }
timeout 300 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/libimage_embed.cpp" || bad "real image: exit $?"
for f in libimage_embed.cpp libimage_embed_literal.inc; do
  if cmp -s "$scratch/ref/$f" "$scratch/mine/$f"; then ok; else bad "real image: $f"; fi
done
# the same files, when they are already right: they are not written again
touch -d @946684800 "$scratch/mine/libimage_embed.cpp" "$scratch/mine/libimage_embed_literal.inc"
timeout 300 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/libimage_embed.cpp" || bad "rerun: exit $?"
if [ "$(stat -c %Y "$scratch/mine/libimage_embed.cpp")" = 946684800 ] && [ "$(stat -c %Y "$scratch/mine/libimage_embed_literal.inc")" = 946684800 ]; then ok; else bad "rerun wrote an unchanged file"; fi
# a file with other text is written right
printf 'stale\n' > "$scratch/mine/libimage_embed.cpp"
timeout 300 "$scratch/mkimage" --encode "$scratch/ref/libimage.bin" "$scratch/mine/libimage_embed.cpp" || bad "stale: exit $?"
if cmp -s "$scratch/ref/libimage_embed.cpp" "$scratch/mine/libimage_embed.cpp"; then ok; else bad "stale file not replaced"; fi

# (2) the error exits
timeout 60 "$scratch/mkimage" > /dev/null 2>&1; [ $? = 2 ] && ok || bad "no arguments: not exit 2"
timeout 60 "$scratch/mkimage" "$scratch/ref/libimage.bin" "$scratch/x/libimage_embed.cpp" > /dev/null 2>&1; [ $? = 3 ] && [ ! -e "$scratch/x" ] && ok || bad "build mode: not exit 3 with nothing written"
timeout 60 "$scratch/mkimage" --encode "$scratch/nope.bin" "$scratch/mine/none.cpp" > /dev/null 2>&1; [ $? = 1 ] && [ ! -e "$scratch/mine/none.cpp" ] && ok || bad "missing image: not exit 1"

# (3) images that FTLC's mkimage did not build: random bytes of several sizes, and an embed name without .cpp
for n in 0 1 2 7 100 4096 65535 65536 65537 131072 300000 1048576; do
  head -c "$n" /dev/urandom > "$scratch/img$n.bin"
  mkdir -p "$scratch/s$n" "$scratch/t$n"
  timeout 300 "$scratch/encode_ref" "$scratch/img$n.bin" "$scratch/s$n/emb.cpp" || { echo "FAIL harness $n"; exit 1; }
  timeout 300 "$scratch/mkimage" --encode "$scratch/img$n.bin" "$scratch/t$n/emb.cpp" || bad "size $n: exit $?"
  for f in emb.cpp emb_literal.inc; do
    if cmp -s "$scratch/s$n/$f" "$scratch/t$n/$f"; then ok; else bad "size $n: $f"; fi
  done
done
mkdir -p "$scratch/s-nocpp" "$scratch/t-nocpp"
timeout 300 "$scratch/encode_ref" "$scratch/img300000.bin" "$scratch/s-nocpp/emb" || exit 1
timeout 300 "$scratch/mkimage" --encode "$scratch/img300000.bin" "$scratch/t-nocpp/emb" || bad "no .cpp: exit $?"
for f in emb emb_literal.inc; do
  if cmp -s "$scratch/s-nocpp/$f" "$scratch/t-nocpp/$f"; then ok; else bad "no .cpp: $f"; fi
done

echo "mkimage: $same same, $differ different"
[ "$differ" -eq 0 ] || exit 1

# mkembed
