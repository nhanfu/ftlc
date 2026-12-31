static const int g[4] = {1, 2, 3, 4};
int f(int i) {
  const int a[4] = {1, 2, 3, 4};
  return a[i & 3] + g[i & 3];
}
int main(void) { return f(1); }
