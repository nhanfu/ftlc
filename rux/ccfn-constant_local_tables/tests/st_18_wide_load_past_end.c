long f(int i) {
  const int a[3] = {1, 2, 3};
  return *(const long *)(a + (i & 1));
}
int main(void) { return (int)f(1); }
