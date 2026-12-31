int f(int n, int k) {
  int s = 1;
  for (int i = 0; i < n; i++) {
    if (s == k) s = s * 5; else s = s + i;
  }
  int t = 2;
  for (int i = 0; i < n; i++) {
    if (t == i) t = t + 7; else t = t * 2 - i;
  }
  return s + t;
}
int main(void) { return f(5, 4); }
