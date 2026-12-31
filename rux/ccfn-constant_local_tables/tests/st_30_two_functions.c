int f(int i) {
  const int a[3] = {4, 5, 6};
  return a[i % 3];
}
int g(int i) {
  const short b[2] = {-7, 8};
  return b[i & 1];
}
int main(void) { return f(1) + g(1); }
