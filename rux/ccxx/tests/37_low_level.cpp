#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
typedef int (*Op)(int, int);
static int add(int a, int b) { return a + b; }
static int mul(int a, int b) { return a * b; }
struct Vec { int *data = nullptr; int n = 0, cap = 0;
  void push(int v) { if (n == cap) { cap = cap ? cap * 2 : 4; data = (int *)realloc(data, cap * sizeof(int)); } data[n++] = v; }
  int &operator[](int i) { return data[i]; }
  int operator[](int i) const { return data[i]; }
  int size() const { return n; }
  ~Vec() { free(data); } };
static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
struct Item { char name[16]; double w; };
int main() {
  Op ops[2] = {add, mul};
  for (int i = 0; i < 2; ++i) printf("%d ", ops[i](6, 7));
  Vec v; for (int i = 0; i < 10; ++i) v.push((i * 37) % 11);
  qsort(v.data, v.size(), sizeof(int), cmp);
  for (int i = 0; i < v.size(); ++i) printf("%d,", v[i]);
  v[0] += 100; const Vec &cv = v; printf(" %d\n", cv[0]);
  Item items[3]; strcpy(items[0].name, "apple"); items[0].w = 1.5; strcpy(items[1].name, "kiwi"); items[1].w = 0.25; strcpy(items[2].name, "melon"); items[2].w = 2.75;
  double total = 0; for (const auto &it : items) total += it.w;
  printf("%8.3f|%-8s|%+d|%x|%o\n", total, items[1].name, 42, 255, 8);
  printf("%d %d %d %d\n", -7 / 2, -7 % 2, 7 >> 1, -16 >> 2);
  uint8_t u = 250; u += 10; int8_t s = 127; s++; uint32_t w = 0; w--; printf("%d %d %u\n", u, s, w);
  int64_t big = 1LL << 40; printf("%lld %llu\n", (long long)big, (unsigned long long)(big * 3));
  printf("%.4f %.4f %d\n", sqrt(2.0), pow(2.0, 0.5), (int)floor(-2.5));
  char buf[32]; snprintf(buf, sizeof buf, "%s-%03d", items[2].name, 7); printf("%s %zu\n", buf, strlen(buf));
  int m[3][3] = {{1,2,3},{4,5,6},{7,8,9}}; int tr = 0; for (int i = 0; i < 3; i++) tr += m[i][i]; int *p = &m[0][0]; printf("%d %d\n", tr, *(p + 5));
  int k = 0; do { switch (k) { case 0: printf("z"); case 1: printf("o"); break; default: printf("d"); } } while (++k < 4); printf("\n");
  return 0;
}
