# the environment of the two runs: stdin, descriptors, the time limit, and what stays behind
printf '#include <stdio.h>\nint main(void) { int c, n = 0, s = 0; while ((c = getchar()) != EOF) ++n, s = s * 31 + c; printf("%%d %%d\\n", n, s); }\n' > in.c
seq 1 50000 > data
"$F" --diff-opt in.c < data > log/o1 2>&1; echo "status $?" >> log/status
cat data | "$F" --diff-opt in.c > log/o2 2>&1; echo "status $?" >> log/status
"$F" run in.c < data > log/o3 2>&1; echo "status $?" >> log/status
"$F" --diff-opt in.c <&- > log/o4 2>&1; echo "status $?" >> log/status
"$F" --diff-opt in.c < . > log/o5 2>&1; echo "status $?" >> log/status
cat > fds.c <<'END'
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
int main(int argc, char** argv) {
  for (int i = 0; i < 100; ++i) {
    struct stat st;
    if (fstat(i, &st) == 0 && i < 10) printf("%d %o %ld %d\n", i, st.st_mode, (long)st.st_nlink, fcntl(i, F_GETFL));
    else if (fstat(i, &st) == 0) printf("%d open\n", i);
  }
  return 9;
}
END
t run fds.c
t run --cache=off fds.c
t --diff-opt fds.c
printf '#include <unistd.h>\nint main(int c, char** v) { if (c > 2) alarm(0); if (c > 1) sleep(30); return 0; }\n' > slow.c
export FTLC_DIFF_TIMEOUT=1
t --diff-opt slow.c x
t --diff-opt --diagnostics-format=json slow.c x
t --diff-opt slow.c x y
t --diff-opt slow.c
for v in 0 -5 x 3x '' 2147483648 4294967297; do FTLC_DIFF_TIMEOUT=$v; t --diff-opt slow.c; done
printf '#include <stdio.h>\nint main(void) {\n#ifdef __OPTIMIZE__\nremove("f");\n#endif\nFILE* f = fopen("f", "a"); fputs("x", f); return ftell(f); }\n' > file.c
t --diff-opt file.c
