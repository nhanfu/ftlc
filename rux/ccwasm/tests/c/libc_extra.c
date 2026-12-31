#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
int main(void) {
  char buf[] = "  a,b;c ";
  char *t = strtok(buf, " ,;");
  while (t) {
    printf("<%s>", t);
    t = strtok(0, " ,;");
  }
  printf("\n%s %d %d\n", strpbrk("key=val", "="), (int)(long)strspn("123abc", "0123456789"),
         strstr("abc", "x") == 0);
  printf("%s\n", strstr("abcde", "cd"));
  char *e;
  errno = 0;
  long v = strtol("99999999999999999999999", &e, 10);
  printf("%d %d %s\n", errno == ERANGE, v == 9223372036854775807L, strerror(EINVAL));
  printf("%lu %lld %lu\n", strtoul("ff", 0, 16), strtoll("-9223372036854775807", 0, 10),
         (unsigned long)strtoul("4294967300", 0, 10));
  printf("%.2f %.2f\n", strtod("3.75e2", 0), atof("0.125"));
  printf("%d %d %d %d\n", isalpha('a'), isdigit('5'), isspace(' '), toupper('q'));
  return 0;
}
