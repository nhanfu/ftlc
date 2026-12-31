int a[16];
int f(int x) {
  int t = x - 1;
  int y = a[x];
  a[t] = y;
  return a[t] + t;
}
int main(void) { return f(5); }
