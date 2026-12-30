#!/bin/sh
# Compares cclex with the reference token dump on the output of `stage2 -E` for every .cpp and .h of an FTLC source
# tree. usage: FTLC=tree CCLEX=binary REFDUMP=binary OUT=dir corpus.sh
# Each file gets a line in OUT/results.txt: SAME, DIFF, UNSUPPORTED (cclex ends with status 3), RUXERR (any other
# status), REFERR (the reference fails) or S2ERR (stage2 -E fails). OUT gets the per-file outputs too.
tree=${FTLC:?set FTLC to the FTLC source tree}
rux=${CCLEX:?set CCLEX to the built cclex}
ref=${REFDUMP:?set REFDUMP to the built reference dump}
out=${OUT:?set OUT to a scratch directory}
s2="$tree/build/stage2"
mkdir -p "$out" || exit 1
: > "$out/results.txt"
cd "$tree" || exit 1
find src plugins -name '*.cpp' -o -name '*.h' | sort | while read -r f; do
  name=$(echo "$f" | tr '/' '_')
  pp="$out/$name.pp"
  flags="-std=c++23 -E -Isrc -Ibuild/gen"
  case "$f" in *.h) flags="-x c++ -std=c++23 -E -Isrc -Ibuild/gen";; esac
  if ! timeout 300 "$s2" $flags "$f" > "$pp" 2> "$out/$name.s2err"; then
    echo "$f S2ERR" >> "$out/results.txt"; continue
  fi
  timeout 300 "$ref" "$pp" > "$out/$name.ref" 2> "$out/$name.referr"; rr=$?
  timeout 300 "$rux" < "$pp" > "$out/$name.rux" 2> "$out/$name.ruxerr"; rx=$?
  if [ $rr -ne 0 ]; then echo "$f REFERR $rr" >> "$out/results.txt"
  elif [ $rx -eq 3 ]; then echo "$f UNSUPPORTED" >> "$out/results.txt"
  elif [ $rx -ne 0 ]; then echo "$f RUXERR $rx" >> "$out/results.txt"
  elif cmp -s "$out/$name.ref" "$out/$name.rux"; then echo "$f SAME" >> "$out/results.txt"
  else echo "$f DIFF" >> "$out/results.txt"; fi
  rm -f "$pp"
done
echo "corpus: $(cut -d' ' -f2 "$out/results.txt" | sort | uniq -c | tr -s ' ' | tr '\n' ' ')"
