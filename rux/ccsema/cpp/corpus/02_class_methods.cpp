#include <stdio.h>
struct Point {
  int x;
  int y;
  void set(int a, int b);
  int sum() const;
};
void Point::set(int a, int b) { x = a; y = b; }
int Point::sum() const { return x + y; }
int main() {
  Point p;
  p.set(3, 4);
  Point *q = &p;
  q->set(10, 20);
  printf("%d %d\n", p.sum(), q->sum());
  return 0;
}
