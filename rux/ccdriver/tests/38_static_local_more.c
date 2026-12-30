int printf(const char *fmt, ...);
struct Counter { int hits; double total; char tag; };
int bump(int x) {
  static int calls = 1;
  static struct Counter c = { 2, 1.5, 'k' };
  static int hist[4] = { 3, 4, 5, 6 };
  calls++;
  c.hits += x;
  c.total += (double)x * 0.5;
  hist[x & 3] += calls;
  return calls + c.hits + hist[x & 3];
}
int main(void) {
  int r = 0;
  for (int i = 0; i < 5; i++) r += bump(i);
  printf("%d\n", r);
  int t = bump(2);
  printf("%d\n", t);
  return (r + t) & 127;
}
