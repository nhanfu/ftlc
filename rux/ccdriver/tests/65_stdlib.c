#include <stdlib.h>
#include <stdio.h>
int main(void) {
  int *p = malloc(10 * sizeof(int));
  if (!p) return 91;
  for (int i = 0; i < 10; i++) p[i] = i * i;
  int sum = 0;
  for (int i = 0; i < 10; i++) sum += p[i];
  p = realloc(p, 20 * sizeof(int));
  if (!p) return 92;
  for (int i = 10; i < 20; i++) p[i] = i;
  int sum2 = 0;
  for (int i = 10; i < 20; i++) sum2 += p[i];
  free(p);
  char *s = calloc(4, 1);
  if (!s) return 93;
  s[0] = 'h'; s[1] = 'i'; s[2] = 0;
  printf("%d %d %s %d %d %ld\n", sum, sum2, s, abs(-7), atoi("123"), strtol("0x2a", 0, 0));
  free(s);
  return (int)(labs(-9L) + labs(4L));
}
