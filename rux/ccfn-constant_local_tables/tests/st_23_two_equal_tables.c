int f(int i, int j) {
  const int a[4] = {9, 8, 7, 6};
  const int b[4] = {9, 8, 7, 6};
  return a[i & 3] * b[j & 3];
}
int main(void) { return f(1, 2); }
