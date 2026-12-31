int g;
int f(int n, int d) {
  int t = 0;
  for (int i = 0; i < n; i++) {
    if (t > 50) break;
    t += g * d + i;
  }
  return t;
}
int main(void) { g = 3; return f(20, 2); }
