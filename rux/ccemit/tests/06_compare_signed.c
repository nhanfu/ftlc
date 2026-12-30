int main(void) {
  int a = -7;
  int b = 3;
  long c = -10000000000L;
  long d = 5000000000L;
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
