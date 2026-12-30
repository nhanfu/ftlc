#include <stdio.h>
int find(int *a, int n, int key) {
  int i = 0;
  int r = -1;
again:
  if (i >= n) goto done;
  if (a[i] == key) { r = i; goto done; }
  i++;
  goto again;
done:
  return r;
}
int main(void) {
  int a[6] = {5, 9, 2, 7, 9, 1};
  int n = 0;
  int j;
  printf("%d %d %d\n", find(a, 6, 7), find(a, 6, 9), find(a, 6, 4));
  j = 0;
  loop:
  n += j;
  j++;
  if (j < 10) goto loop;
  printf("%d\n", n);
  return 0;
}
