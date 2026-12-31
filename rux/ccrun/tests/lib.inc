# the functions of the tests. $F is the program under test, $W the test's directory.

# t ARGS..: runs $F ARGS, and records its stdout, stderr and status in log/
t() {
  printf '== %s\n' "$*" >> "$W/log/out"
  printf '== %s\n' "$*" >> "$W/log/err"
  "$F" "$@" >> "$W/log/out" 2>> "$W/log/err"
  echo "status $? $*" >> "$W/log/status"
}

# note TEXT..: more facts to compare
note() { echo "$*" >> "$W/log/note"; }

# a program that prints its name, its arguments and TEXT, and returns STATUS: prog FILE TEXT STATUS
prog() {
  cat > "$1" <<END
#include <stdio.h>
int main(int argc, char** argv) {
  for (int i = 0; i < argc; ++i) printf("[%s]", argv[i]);
  printf(" $2\n");
  return $3;
}
END
}

# the names in the run cache, with their number of links, sorted
runs() { note "$(ls "${1:-cache}/run" | LC_ALL=C sort | tr '\n' ' ')"; }
