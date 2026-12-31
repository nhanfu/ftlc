int f(int n, int k) {
  int acc = 1, hits = 0;
  for (int i = 0; i < n; i++) {
    if (acc == k) { acc = acc * 3 + 1; hits++; }
    else acc = acc + i;
  }
  return acc + hits;
}
int main(void) { return f(9, 4); }
