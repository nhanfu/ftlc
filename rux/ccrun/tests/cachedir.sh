prog a.c hi 0
t run a.c
FTLC_CACHE_DIR=cache-rel; t run a.c; t run a.c
FTLC_CACHE_DIR=cache-a/b//c/; t run a.c
mkdir -p cache-full/x; FTLC_CACHE_DIR=cache-full; t run a.c
mkdir cache-empty; FTLC_CACHE_DIR=cache-empty; t run a.c
: > cache-file; FTLC_CACHE_DIR=cache-file; t run a.c 1
FTLC_CACHE_DIR=cache-file/sub; t run a.c 2
mkdir cache-runfile; : > cache-runfile/run; FTLC_CACHE_DIR=cache-runfile; t run a.c 3
FTLC_CACHE_DIR=; t run a.c
export XDG_CACHE_HOME="$W/cache-xdg"; t run a.c
XDG_CACHE_HOME=; t run a.c
unset XDG_CACHE_HOME FTLC_CACHE_DIR; t run a.c
HOME=; t run a.c
unset HOME; t run a.c
export FTLC_CACHE_DIR="$W/cache-no" FTLC_NOCACHE
for v in 1 '' 0 00; do FTLC_NOCACHE=$v; t run a.c "$v"; done
unset FTLC_NOCACHE
export FTLC_CACHE=0; t run a.c
umask 077; FTLC_CACHE_DIR="$W/cache-umask"; t run a.c
