#include <stdio.h>
#include <string.h>
int main(void) {
  const char *s = "the quick brown fox jumps over the lazy dog";
  char *p;
  p = strchr(s, 'q');
  printf("%ld\n", (long)(p - s));
  p = strrchr(s, 'o');
  printf("%ld\n", (long)(p - s));
  p = strstr(s, "fox");
  printf("%s\n", p);
  printf("%p\n", (void *)strstr(s, "cat"));
  printf("%d\n", strchr(s, 'z') != NULL);
  return 0;
}
