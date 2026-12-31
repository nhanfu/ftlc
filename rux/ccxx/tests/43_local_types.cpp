#include <stdio.h>
typedef struct T_ { int a; } T;
typedef struct { int b; } U;
typedef enum { RED, GREEN } Color;
typedef union { int i; unsigned u; } W;
struct { int a; } g = {4};
struct Outer {
  int run() {
    struct P { int x; int twice() { return x * 2; } };
    P p{21};
    return p.twice();
  }
};
namespace n {
int f() {
  struct P { int y; };
  P p{5};
  return p.y;
}
}
int h() {
  struct P { double z; P(double z) : z(z) {} } p(1.5);
  return (int)(p.z * 2);
}
int main() {
  T t{1}; T_ t2{2}; U u{3}; Color c = GREEN; W w; w.i = -1;
  struct Node { int v; Node *next; };
  Node a{1, nullptr}, b{2, &a};
  int s = 0; for (Node *p = &b; p; p = p->next) s = s * 10 + p->v;
  struct { int k; } anon = {7};
  Outer o;
  printf("%d %d %d %d %u %d %d %d %d %d %d\n", t.a, t2.a, u.b, c, w.u, g.a, o.run(), n::f(), h(), s, anon.k);
  return 0;
}
