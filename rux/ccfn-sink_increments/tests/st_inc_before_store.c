int a[64];
int f(int i, int x) {
  int j = i + 1;
  a[i] = x;
  a[j] = x * 2;
  return a[j];
}
int main(void) { return f(3, 4); }
