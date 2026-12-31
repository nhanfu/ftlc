prog a.c hello 3
t run a.c
t run a.c x 'y z' '' --help -o
note "$(cat cache/stats)"
prog a.c changed 0
t run a.c
t run ./a.c
t run "$W/a.c" 1
mkdir d; cd d
t run ../a.c
cd ..
ln -s a.c link.c
t run link.c
t run -O0 a.c
t run -O0 -DX=1 -I . -D Y a.c -DZ
t run -- a.c
t run -O1 -- a.c --
runs
note "$(cat cache/stats) $(cat cache/CACHEDIR.TAG)"
