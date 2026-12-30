int f(int x) {
  int r = 0;
  if (x < 0) r = -1;
  else if (x == 0) r = 0;
  else if (x < 10) r = 1;
  else if (x < 100) r = 2;
  else r = 3;
  if (x & 1) r += 10;
  if (x & 2) r += 20;
  if (x & 4) r += 40;
  if (x & 8) r += 80;
  return r;
}
int join(int a, int b) {
  int r;
  if (a) r = b + 1; else r = b - 1;
  if (b) r += a * 2; else r -= a * 3;
  return r;
}
int main(void) { return f(37) + join(2, -3); }
