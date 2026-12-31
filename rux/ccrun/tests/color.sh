prog a.c hi 0
echo 'int f() { return x; }' > bad.c
mkdir d
for v in 1 0 ''; do
  export FORCE_COLOR=$v
  t run --help
  t --diff-opt --help
  t run
  t run bad.c
  t run bad.c a.c 1
  t run --cache=x
  t run @d
  t run --diagnostics-format=json --cache=x
done
export FORCE_COLOR=yes NO_COLOR=1
t run --help
unset FORCE_COLOR
t run --help
