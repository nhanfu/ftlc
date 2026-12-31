int f(int n) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    const int a[4] = {1, 2, 3, 4};
    s += a[i & 3];
  }
  return s;
}
int main(void) { return f(9); }
