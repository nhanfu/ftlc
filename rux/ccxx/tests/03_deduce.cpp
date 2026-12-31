#include <stdio.h>
template <typename T>
T largest(T a, T b) { return a > b ? a : b; }
template <typename T>
void swap_them(T &a, T &b) { T t = a; a = b; b = t; }
template <typename T>
T sum(const T *p, int n) {
  T s = 0;
  for (int i = 0; i < n; i++) s += p[i];
  return s;
}
template <typename T>
struct Box { T v; };
template <typename T>
T unbox(Box<T> &b) { return b.v; }
template <class A, class B>
B second(A a, B b) { return b; }
struct P { int x; };
int get(P p) { return p.x; }
template <typename T>
int twice_get(T t) { return 2 * get(t); }

int main() {
  int x = 3, y = 9;
  swap_them(x, y);
  long big[3]; big[0] = 1; big[1] = 2; big[2] = 3000000000L;
  int small[2]; small[0] = 4; small[1] = 5;
  Box<long> b;
  b.v = 77;
  P p;
  p.x = 21;
  printf("%d %d\n", x, y);
  printf("%d %ld\n", largest(x, y), largest(5L, 2L));
  printf("%ld %d\n", sum(big, 3), sum(small, 2));
  printf("%ld %d %ld\n", unbox(b), second(1L, 2), second('a', 5000000000L));
  printf("%d %d\n", twice_get(p), largest(largest(1, 2), 3));
  return 0;
}
