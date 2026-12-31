int f(int n) {
  int best = 0;
  for (int i = 0; i < n; i++) {
    int v = i * 5 % 7;
    if (v > best) best = v;
  }
  return best;
}
int main(void) { return f(10); }
