#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fnmatch.h>
#include <time.h>
#include <errno.h>

int main(void) {
  const char *names[] = {"alpha.c", "beta.h", "Makefile", "src/main.c", "a1b2.txt"};
  const char *pats[] = {"*.c", "*.h", "Make*", "src/*.c", "a?b?"};
  for (int p = 0; p < 5; p++) {
    for (int i = 0; i < 5; i++) putchar(fnmatch(pats[p], names[i], 0) == 0 ? '1' : '0');
    putchar('\n');
  }
  struct tm t;
  memset(&t, 0, sizeof t);
  t.tm_year = 125;
  t.tm_mon = 11;
  t.tm_mday = 31;
  t.tm_hour = 23;
  t.tm_min = 59;
  t.tm_sec = 58;
  char tb[80];
  strftime(tb, sizeof tb, "%Y-%m-%d %H:%M:%S", &t);
  printf("%s wday=%d yday=%d\n", tb, t.tm_wday, t.tm_yday);
  errno = 0;
  char *end = NULL;
  long v = strtol("0x7fffffffzz", &end, 0);
  printf("%ld %s %d\n", v, end, errno);
  errno = ENOENT;
  printf("%s\n", strerror(errno));
  return 0;
}
