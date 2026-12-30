#include <string.h>
#include <stdio.h>
int main(void) {
  char a[64], b[64];
  strcpy(a, "hello");
  strcat(a, " world");
  strncpy(b, "abcde", 5);
  b[5] = 0;
  printf("%s|%s|%d|%d|%d\n", a, b, (int)strlen(a), strcmp(a, "hello world"), strncmp(b, "abcxy", 3));
  strncat(b, "XYZ", 2);
  printf("%s|%d|%d|%d\n", b, (int)strspn(b, "abcde"), (int)strcspn(b, "XY"), (int)strlen(b));
  char c[64];
  memset(c, 'x', 10); c[10] = 0;
  memcpy(c, "abcdef", 6);
  memmove(c + 2, c, 6);
  if (memcmp(c, "ababcdef", 8) == 0) puts("mem-ok");
  printf("%s %d\n", c, (int)strlen(c));
  return (int)(strlen(c) + (strcmp(b, "abcdeXY") == 0));
}
