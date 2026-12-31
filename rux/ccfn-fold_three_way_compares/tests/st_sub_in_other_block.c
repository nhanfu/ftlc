int f(int a, int b, int k) {
  int t = (a > b) - (a < b);
  if (k) return t == 1;
  return t >= 0;
}
int main(void) { return f(1, 2, 1) + f(2, 1, 0); }
