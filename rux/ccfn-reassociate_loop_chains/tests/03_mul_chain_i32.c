int f(int n, int a, int b) {
  int s = 1;
  for (int i = 0; i < n; i++) { s = s * a; s = s * b; }
  return s;
}
int main(void) { return f(10, 3, 4); }
