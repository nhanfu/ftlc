#include <stdio.h>
#include <cstring>
#include <cstdlib>
#include <cmath>
typedef long ll;
using ull = unsigned long;
enum Color { RED, GREEN = 5, BLUE };
enum class K : int { A, B };
constexpr int N = 4;
int table[N] = {1, 2, 3, 4};
const char *names[] = {"a", "b"};
struct P { int x, y; };
struct Node { int v; Node *next; };
struct C { int v; C() : v(7) {} };
bool even(int x) { return x % 2 == 0; }

int main() {
  int d[3] = {1, 2, 3};
  int m[2][3] = {{1, 2, 3}, {4}};
  P p[2] = {{1, 2}, {3}};
  int x{5};
  long y{};
  char s[] = "hi";
  ll big = 8000000000L;
  ull u = sizeof(int) + sizeof d;
  printf("%d %d %d %d %d %ld %s %s %s\n", d[2], m[0][2], m[1][2], p[0].y, p[1].y, y, s, names[1], x > 1 ? "big" : "small");
  printf("%ld %lu %d %d %d\n", big, u, GREEN, BLUE, table[3]);
  K k = K::B;
  if (k == K::B && !even(3)) printf("yes %d\n", (int)k);
  auto v = 5;
  auto q = d;
  auto &r = v;
  r = 8;
  int sum = 0;
  for (int e : d) sum += e;
  for (auto &e : d) e *= 2;
  for (const auto &e : d) sum += e;
  printf("%d %d %d\n", v, q[1], sum);
  for (int i = 0; i < 5; i++)
    switch (i) {
    case 0:
    case 1: printf("a"); break;
    case N - 2: { printf("b"); break; }
    case 3: printf("t");
    default: printf("c");
    }
  printf("\n");
  double f = 3.7;
  printf("%d %d %ld %.2f\n", (int)f, int(f * 2), static_cast<long>(f), sqrt(16.0));
  char buf[8];
  strcpy(buf, "abc");
  int *h = (int *)malloc(4 * sizeof(int));
  h[3] = abs(-4);
  printf("%d %d %d\n", (int)strlen(buf), strcmp(buf, "abc"), h[3]);
  free(h);
  int *a = table, *end = table + N;
  long total = 0;
  while (a != end) total += *a++;
  Node n1 = {1, nullptr};
  Node n2 = {2, &n1};
  for (Node *n = &n2; n != nullptr; n = n->next) total += n->v;
  C cs[3];
  printf("%ld %ld %d\n", total, end - table, cs[2].v);
  return 0;
}
