int f(int n, int a, int b) {
  int s = 0;
  for (int i = 0; i < n; i++) { s = s + a; s = s + b; s = s + 7; }
  return s;
}
int main(void) { return f(10, 3, 4); }
