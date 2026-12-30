#include <stdio.h>
#define LOG(fmt, ...) printf("%s: " fmt "\n", #fmt, __VA_ARGS__)
#define COUNT(...) (sizeof((int[]){__VA_ARGS__}) / sizeof(int))
#define MAXOF(a, b) ((a) > (b) ? (a) : (b))
int main(void) {
  LOG("%d+%d", 2, 3);
  LOG("%s=%ld", "x", 42L);
  printf("%d\n", (int)COUNT(1, 2, 3, 4));
  printf("%d\n", MAXOF(3, MAXOF(9, 4)));
  return 0;
}
