int f(int i) {
  const int a[4] = {10, 20, 30, 40};
  return a[i & 3];
}
int g(int i) {
  const short b[3] = {-1, 7, 300};
  return b[i % 3];
}
int main(void) { return f(1) + g(2); }
