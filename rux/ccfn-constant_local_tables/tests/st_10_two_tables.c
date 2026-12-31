extern int use(const int *p);
int f(int i, int j) {
  const int a[4] = {1, 2, 3, 4};
  const int b[3] = {10, 20, 30};
  return a[i & 3] + b[j % 3] + use(b);
}
int main(void) { return f(1, 2); }
