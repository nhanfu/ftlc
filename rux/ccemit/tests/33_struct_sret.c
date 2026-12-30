struct Point { int x; int y; };
struct Point make_point(int x, int y) {
  struct Point p;
  p.x = x;
  p.y = y;
  return p;
}
int sum_point(struct Point p) { return p.x * 3 + p.y; }
int main(void) {
  struct Point a = make_point(10, 20);
  struct Point b;
  b = make_point(7, 11);
  int s = sum_point(a) + sum_point(b);
  return s & 255;
}
