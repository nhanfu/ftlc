int main(void) {
  unsigned int a = 4000000000u;
  unsigned int b = 3u;
  unsigned long c = 18000000000000000000ULL;
  unsigned long d = 5UL;
  int r = 0;
  r += (a < b);
  r += (a <= b);
  r += (a > b);
  r += (a >= b);
  r += (a == b);
  r += (a != b);
  r += (c < d);
  r += (c <= d);
  r += (c > d);
  r += (c >= d);
  r += (c == d);
  r += (c != d);
  return r;
}
