#include <stdio.h>
template <typename T>
struct Box {
  T v;
  Box(T x) : v(x) {}
  T get() const { return v; }
  void add(T d);
};
template <typename T>
void Box<T>::add(T d) { v = d; }

template <class A, class B = long>
struct Pair {
  A first;
  B second;
};

template <int N>
struct Buf {
  int data[N];
  int size() const { return N; }
};

struct Point { int x; int y; };

template <typename T>
T largest(T a, T b) { return a > b ? a : b; }

int main() {
  Box<int> a(3);
  a.add(7);
  Box<long> b(5000000000L);
  b.add(5000000001L);
  Box<Box<int>*> pa(&a);
  Pair<int> p;
  p.first = 7;
  p.second = 8000000000L;
  Buf<4 + 2> buf;
  for (int i = 0; i < buf.size(); i++) buf.data[i] = i * i;
  Pair<Point, Box<int> *> q;
  q.first.x = 1;
  q.first.y = 2;
  q.second = &a;
  printf("%d %ld %d\n", a.get(), b.get(), pa.get()->get());
  printf("%d %ld %d %d\n", p.first, p.second, buf.size(), buf.data[5]);
  printf("%d %d %d\n", q.first.x, q.first.y, q.second->v);
  printf("%d %ld\n", largest<int>(3, 9), largest<long>(2, 1));
  return 0;
}
