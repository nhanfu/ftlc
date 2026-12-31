cat > s <<'END'
#!/usr/bin/env -S ftlc run
#include <cstdio>
#include <string>
int main(int argc, char** argv) { std::string s = argc > 1 ? argv[1] : "none"; printf("%s %d\n", s.c_str(), argc); }
END
prog b.c b 0
t run s
t run s arg
t run -std=c++20 s arg
cp s s.txt; t run s.txt
t run -x c b.c
printf 'int main(void) { int class = 4; return class; }\n' > plain
t run -xc plain
t run -x c plain
t run plain
printf 'int main() { return 7; }\n' > in
"$F" run - < in; echo "status $?" >> log/status
t run -
"$F" run --cache=off - a b < in; echo "status $?" >> log/status
