struct P { int x; long y; };
long f(int a) {
  struct P p;
  p.x = a;
  p.y = a * 2L;
  if (a > 3) p.x += 1;
  return p.x + p.y;
}
int main(void) { return (int)f(5); }
