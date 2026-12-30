#include <stdio.h>
struct a { char c; int i; };
struct b { char c; double d; char e; };
union un { char c[13]; long l; };
int main(void) {
  printf("%d %d %d %d\n", (int)sizeof(char), (int)sizeof(short), (int)sizeof(int), (int)sizeof(long));
  printf("%d %d %d\n", (int)sizeof(long long), (int)sizeof(void *), (int)sizeof(double));
  printf("%d %d %d\n", (int)sizeof(struct a), (int)sizeof(struct b), (int)sizeof(union un));
  printf("%d\n", (int)sizeof(int[7]));
  return 0;
}
