int f(int n, int k) {
  int acc = 0, hits = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      if (acc == k + j) { acc = acc * 2 + 1; hits++; }
      else acc = acc + j;
    }
  }
  return acc + hits;
}
int main(void) { return f(4, 3); }
