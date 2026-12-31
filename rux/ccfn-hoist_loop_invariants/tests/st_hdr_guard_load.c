int a[8];
int sink;
int f(int n, int *p) {
  int t = 0;
  if (n > 0) {
    int i = 0;
    while (i < n) { t += *p; sink += a[1]; i++; }
  }
  return t;
}
int main(void) { int x = 2; return f(4, &x); }
