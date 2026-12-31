# in a mount namespace of its own: mounts the program on itself, so that rename over it fails, then runs it
/usr/bin/env PATH=/usr/sbin:/usr/bin:/sbin:/bin mount --bind "$1" "$1" || exit 98
exec "$@"
