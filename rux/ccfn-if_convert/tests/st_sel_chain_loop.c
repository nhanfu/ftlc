int f(int n, int a) {
  int m = 0, best = a;
  for (int i = 0; i < n; i++) {
    int v = i * 7 % 5;
    if (v > best) best = v;
    else m = m + v;
  }
  return best + m;
}
int main(void) { return f(9, 3); }
