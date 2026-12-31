int f(int n) {
  const long t[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  long s = 0;
  for (int i = 0; i < n; i++) {
    s = s * 3 + t[i & 7];
  }
  return (int)s;
}
int main(void) { return f(12); }
