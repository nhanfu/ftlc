int f(double a, float b) {
  int x = a == b;
  int y = a != b;
  int z = a < b;
  int p = a <= b;
  int q = a > b;
  int r = a >= b;
  int s = a && b;
  int t = a || 0.0;
  int n = !a;
  if (a) x = x + 1;
  if (a == 0.0) y = y + 1;
  return x + y + z + p + q + r + s + t + n;
}

int main(void) {
  return f(1.0, 2.0f);
}
