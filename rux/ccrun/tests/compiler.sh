# options and environment that reach the compiler
cat > a.cpp <<'END'
#include <iostream>
#ifndef V
#define V 0
#endif
int main(int argc, char** argv) { std::cout << V << ' ' << __cplusplus << ' ' << argv[0] << ' ' << argc << '\n'; }
END
t run a.cpp
t run -std=c++20 -DV=5 a.cpp 1 2
t run -std=c++23 -D V=6 a.cpp
mkdir inc; echo 'enum { H = 8 };' > inc/h.h
printf '#include "h.h"\nint main() { return H; }\n' > h.cpp
t run -I inc h.cpp
t run -Iinc h.cpp
echo 'enum { H = 9 };' > inc/h.h
t run -I inc h.cpp
t run -include inc/h.h -iquote inc h.cpp
t run -I inc h.cpp
note "$(cat cache/stats)"
runs
t run --color always h.cpp
t run --color=never h.cpp
printf '#include <stdio.h>\n#include <stdlib.h>\nint main(void) { puts(getenv("Q") ? getenv("Q") : "unset"); }\n' > env.c
Q=1 t run env.c
Q=2 t run env.c
t run env.c
i=0; big=; while [ $i -lt 3000 ]; do big="$big argument-number-$i"; i=$((i + 1)); done
t run a.cpp $big
t --diff-opt a.cpp $big
long=$(printf '%100000s' '' | tr ' ' x); printf 'int main(int c, char** v) { int n = 0; while (v[1][n]) ++n; return n %% 251; }' > len.c
t run len.c "$long"
# FTLC not set: ccrun starts the ftlc in PATH
mkdir bin; ln -s "$FTLC" bin/ftlc
(unset FTLC; PATH=$W/bin:$PATH; t run a.cpp 1; t --diff-opt a.cpp 1)
