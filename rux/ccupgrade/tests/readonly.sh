# in a mount namespace of its own: makes the directory of the program read-only, then runs it
d=$(PATH=/usr/bin:/bin dirname "$1")
/usr/bin/env PATH=/usr/sbin:/usr/bin:/sbin:/bin /bin/sh -c \
  'mount --bind "$1" "$1" && mount -o remount,bind,ro "$1"' sh "$d" || exit 98
exec "$@"
