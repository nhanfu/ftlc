signed char c = -3;
int f(int n) {
  int t = 0;
  for (int i = 0; i < n; i++) t += c * i;
  return t;
}
int main(void) { return f(4); }
