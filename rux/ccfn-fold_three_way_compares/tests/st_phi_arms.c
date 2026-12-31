int f(int a, int b, int k) {
  int c = k ? (a > b) - (a < b) : -1;
  return c > 0;
}
int g(int a, int b, int k) {
  int c = k ? (a > b) - (a < b) : 1;
  if (c == 0) return 7;
  return c;
}
int h(int a, int b, int k) {
  int c = k ? (a > b) - (a < b) : 2;
  return c > 0;
}
int main(void) { return f(1, 2, 1) + g(1, 2, 0) + h(1, 1, 1); }
