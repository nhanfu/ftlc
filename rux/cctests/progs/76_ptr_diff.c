#include <stdio.h>
int main(void) {
  int arr[10];
  int *p = &arr[2], *q = &arr[7];
  char text[] = "abcdefgh";
  char *s = text + 5;
  int i;
  for (i = 0; i < 10; i++) arr[i] = i * i;
  printf("%ld %d %d\n", (long)(q - p), p < q, *(p + 3));
  printf("%ld %c\n", (long)(s - text), s[-1]);
  printf("%d\n", (int)(q[-5] + p[0]));
  return 0;
}
