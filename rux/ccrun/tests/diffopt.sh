prog a.c hi 4
t --diff-opt a.c
t --diff-opt a.c x 'y z'
t --diff-opt -O2 a.c
t --diff-opt -Os -O1 a.c
t -O2 --diff-opt a.c
t run --diff-opt a.c
t --diff-opt --cache a.c
t --diff-opt --diagnostics-format=json a.c
# programs that tell the two runs apart
cat > d.c <<'END'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#ifdef __OPTIMIZE__
enum { opt = 1 };
#else
enum { opt = 0 };
#endif
static void rep(int c, int n) { while (n-- > 0) putchar(c); }
int main(int argc, char** argv) {
  const char* m = argv[1];
  if (!strcmp(m, "status")) return opt ? 5 : 6;
  if (!strcmp(m, "signal")) { if (opt) raise(SIGKILL); return 0; }
  if (!strcmp(m, "signals")) raise(opt ? SIGKILL : SIGTERM);
  if (!strcmp(m, "line")) printf("one\ntwo\nthree %d\nfour\n", opt);
  if (!strcmp(m, "err")) fprintf(stderr, "e\n%d\n", opt);
  if (!strcmp(m, "both")) printf("%d", opt), fprintf(stderr, "\n\n%d", opt);
  if (!strcmp(m, "short")) printf(opt ? "a\nb\n" : "a\n");
  if (!strcmp(m, "short2")) printf(opt ? "a" : "a\n");
  if (!strcmp(m, "short3")) printf(opt ? "" : "abc");
  if (!strcmp(m, "nl")) printf(opt ? "ab\ncd" : "ab\n\ncd");
  if (!strcmp(m, "nul")) printf("x%cy%d\n", 0, opt), fprintf(stderr, "%d", opt);
  if (!strcmp(m, "ctl")) printf("\t\"\\\x01\x1f\x7f\xc3\xa9\xe2\x82\xac\xf0\x9f\x98\x80\xc3(\xed\xa0\x80\xff%d\r\n", opt);
  if (!strcmp(m, "l199")) rep('q', 198), putchar('0' + opt), putchar('\n');
  if (!strcmp(m, "l200")) rep('q', 199), putchar('0' + opt), putchar('\n');
  if (!strcmp(m, "l201")) rep('q', 200), putchar('0' + opt), putchar('\n');
  if (!strcmp(m, "l200e")) rep('q', 199), putchar('0' + opt);
  if (!strcmp(m, "l201e")) rep('q', 200), putchar('0' + opt);
  if (!strcmp(m, "big")) { for (int i = 0; i < 300000; ++i) printf("%d\n", i + (opt && i == 200000)); }
  if (!strcmp(m, "bigsame")) { for (int i = 0; i < 300000; ++i) printf("%d\n", i); }
  if (!strcmp(m, "edge")) rep('a', 65535), putchar('\n'), rep('b', 65535), putchar('0' + opt);
  if (!strcmp(m, "edge2")) rep('a', 65536), putchar('0' + opt);
  if (!strcmp(m, "tail")) rep('a', 65536), rep('\n', opt);
  return 0;
}
END
for m in same status signal signals line err both short short2 short3 nl nul ctl l199 l200 l201 l200e l201e big bigsame edge edge2 tail; do
  t --diff-opt d.c $m
  t --diff-opt --diagnostics-format=json -O1 d.c $m
done
FORCE_COLOR=1 t --diff-opt d.c line
