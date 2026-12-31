int f(int n) {
  int x = 0;
  int s = 0;
  for (int i = 0; i < n; i++) { x = i * 2; s += x; }
  return s + x;
}
int main(void) { return f(5); }
