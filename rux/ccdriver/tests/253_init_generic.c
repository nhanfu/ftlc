#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <wchar.h>
#include <limits.h>
#include <float.h>
struct pt { int x, y; };
struct shape { const char *name; struct pt pts[3]; int n; union { int r; float f; } u; };
static struct shape shapes[] = {{"tri", {{0,0},{1,0},{0,1}}, 3, {.f = 1.5f}}, [2] = {.name = "dot", .pts[1].y = 9}};
static char grid[3][8] = {"ab", "cdefg", {'x'}};
static int *ptrs[] = {&(int){1}, (int[]){2,3}, 0};
static void duff(int n){ int c = 0, k = (n+7)/8; switch(n%8){case 0: do { c++; case 7: c++; case 6: c++; case 5: c++; case 4: c++; case 3: c++; case 2: c++; case 1: c++; } while(--k > 0);} printf("duff %d\n", c); }
__attribute__((packed)) struct pk { char c; int i; short s; };
int main(void){
  for (int i = 0; i < 3; i++) printf("%s:%d,%d,%d,%g ", shapes[i].name ? shapes[i].name : "-", shapes[i].pts[1].x, shapes[i].pts[1].y, shapes[i].n, shapes[i].u.f); puts("");
  printf("%s|%s|%s|%zu\n", grid[0], grid[1], grid[2], sizeof grid);
  printf("%d %d %d\n", *ptrs[0], ptrs[1][1], ptrs[2] == 0);
  duff(20); duff(8);
  char s[4] = "abcd"; printf("%.4s %zu %d %d\n", s, sizeof "a\0b\x41\101", 'ab', '\n');
  struct pk p[2] = {{1,2,3},{4,5,6}}; printf("%zu %zu %d %d\n", sizeof p, offsetof(struct pk, s), p[1].i, p[1].s);
  wchar_t w[10]; wcscpy(w, L"héllo"); printf("%zu %lc\n", wcslen(w), (wint_t)w[1]);
  printf("%d %u %ld %lld %g %g %d\n", INT_MIN, UINT_MAX, LONG_MAX, LLONG_MIN, DBL_MAX, (double)FLT_EPSILON, CHAR_BIT);
  int arr[] = {1,2,3,4,5}; __typeof__(arr) copy; memcpy(copy, arr, sizeof arr); printf("%d %zu %zu\n", copy[4], sizeof copy, _Alignof(arr));
  const int ci = 5; printf("%s %s\n", _Generic(ci, int: "int", const int: "const int", default: "?"), _Generic("x", char *: "cp", default: "?"));
  unsigned long long h = 1469598103934665603ULL; for (const char *q = "hello world"; *q; q++) { h ^= (unsigned char)*q; h *= 1099511628211ULL; } printf("%llu\n", h);
  double dd = 1e100; float ff = 3.4e38f; long double_ = (long)1e15; printf("%g %g %ld %d\n", dd, ff, double_, (int)-3.9);
  int m = 0; for (;;) { switch (m++) { case 0: continue; case 1: break; default: goto done; } }
done: printf("%d\n", m);
  return 0;
}
