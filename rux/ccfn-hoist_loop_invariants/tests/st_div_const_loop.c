int f(int n, int a) {
  int t = 0;
  for (int i = 0; i < n; i++) t += (a * 3) / 7 + i;
  return t;
}
int main(void) { return f(6, 9); }
