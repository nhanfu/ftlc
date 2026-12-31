prog a.c hi 0
echo '-O0 "-DQ=1 2" -D\ X a.c one' > r1
t run @r1 two @r1
echo '@r3 a.c' > r2; printf "'-O1'\t\"\"-DA\f\v\r\n-DB=\\\\\"x\\\\\"\n" > r3
t run @r2 x
echo '--diff-opt a.c' > r4
t @r4 z
t @r4 @r1
echo 'run a.c' > r5
t @r5 @r5
printf 'run' > r6; t @r6 a.c b
echo '@loop' > loop; t run @loop
t run @missing a.c
t run @missing
t run @ a.c
mkdir d; t run @d
t run a.c @loop
t run -I @r1
t run -I @loop
: > empty; t run @empty a.c @empty
printf '"a.c" "" x\\' > r7; t run @r7 tail
printf 'a.c \0 x\0y z' > r8; t run @r8
runs
