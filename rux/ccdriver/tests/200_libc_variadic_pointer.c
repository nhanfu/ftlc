#include <stdio.h>
#include <string.h>
typedef int (*logf_t)(const char *, ...);
struct L { logf_t fn; int (*f2)(FILE *, const char *, ...); int (*f3)(char *, const char *, ...); };
static struct L l = { printf, fprintf, sprintf };
static void run(logf_t f, int x) { f("run %d %s %.2f\n", x, "ok", x * 1.5); }
int main(void) {
  int (*pf)(const char *, ...) = printf;
  int (*sn)(char *, unsigned long, const char *, ...) = &snprintf;
  char b[64];
  pf("var %d %.1f %s\n", 7, 2.5, "ok");
  run(printf, 3);
  run(pf, 4);
  l.fn("table %d\n", 1);
  l.f2(stdout, "file %s %d\n", "x", 2);
  l.f3(b, "%d-%g", 5, 0.5); puts(b);
  sn(b, sizeof b, "%c%c", 'h', 'i'); puts(b);
  printf("direct %d %d\n", (int)strlen(b), l.fn == pf);
  return 0;
}
