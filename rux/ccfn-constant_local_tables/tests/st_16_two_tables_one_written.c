int f(int i, int j) {
  const int a[4] = {1, 2, 3, 4};
  int b[4] = {5, 6, 7, 8};
  b[j & 3] = 0;
  return a[i & 3] + b[i & 3];
}
int main(void) { return f(1, 2); }
