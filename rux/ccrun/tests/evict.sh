for i in 1 2 3 4 5 6; do prog p$i.c n$i 0; done
export FTLC_RUN_CACHE_MAX=3
for i in 1 2 3 4 5; do t run p$i.c; runs; done
FTLC_RUN_CACHE_MAX=2; t run p6.c; runs
for v in 0 -1 x 5x '' ' 1'; do FTLC_RUN_CACHE_MAX=$v; t run -DV="'$v'" p1.c; runs; done
FTLC_RUN_CACHE_MAX=99999999999999999999; t run -DBIG p1.c; runs
# other names: only regular files without a `.`; equal times are ordered by name
: > cache/run/zz; : > cache/run/aa; : > cache/run/a.b; mkdir cache/run/dir; ln -s aa cache/run/ln; : > cache/run/aa.lock
touch -d @1000 cache/run/zz cache/run/aa cache/run/bb
touch -d @1000.5 cache/run/cc
FTLC_RUN_CACHE_MAX=1000; t run -DW1 p1.c; runs
n=$(ls cache/run | grep -vc '[.]')
FTLC_RUN_CACHE_MAX=$((n - 4)); t run -DW2 p1.c; runs
FTLC_RUN_CACHE_MAX=1; t run -DW3 p1.c; runs
# without CACHEDIR.TAG nothing is removed
rm cache/CACHEDIR.TAG; t run -DW4 p1.c; runs
