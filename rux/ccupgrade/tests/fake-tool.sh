#!/bin/sh
# The curl and wget of the tests: no network. It is copied to the tool directory as `curl` or `wget`. The files for a
# url are $FAKE/KEY.* with the KEY latest, sums or asset: .body the bytes of the download, .http the status that curl
# writes out (200), .rc the exit status (0), .hook commands to run after the download. $FAKE/log gets the arguments,
# with the random part of the temporary names blanked, and the signal state and file descriptors this process got.
PATH=/usr/local/bin:/usr/bin:/bin
fds=
for f in /proc/$$/fd/*; do fds="$fds ${f##*/}"; done
name=${0##*/}
{
  for a in "$0" "$@"; do printf '[%s]' "$a"; done
  printf '\nfds%s ' "$fds"
  grep -E '^Sig(Blk|Ign)' /proc/$$/status | tr '\n' ' '
  printf '\n'
} | sed 's/-upgrade-[A-Za-z0-9]\{6\}/-upgrade-RANDOM/g' >> "$FAKE/log"
out= prev= url=
for a in "$@"; do
  case $prev in -o|-O) out=$a ;; esac
  prev=$a url=$a
done
case $url in
  */latest.txt) key=latest ;;
  */checksums.txt) key=sums ;;
  *) key=asset ;;
esac
# the temporary file is there already, private and empty
stat -c 'file %a %s' "$out" >> "$FAKE/log"
if [ -f "$FAKE/$key.body" ]; then cat "$FAKE/$key.body" > "$out"; fi
if [ -f "$FAKE/$key.hook" ]; then . "$FAKE/$key.hook"; fi
if [ "$name" = curl ]; then
  if [ -f "$FAKE/$key.http" ]; then cat "$FAKE/$key.http"; else printf 200; fi
fi
if [ -f "$FAKE/$key.rc" ]; then exit "$(cat "$FAKE/$key.rc")"; fi
exit 0
