int f(int a, int b, int c, int d) {
  if (a < 10 && b > 2 && c < 4 && d == 7) return a + b + c;
  return d;
}
int main(void) { return f(1, 3, 2, 7); }
