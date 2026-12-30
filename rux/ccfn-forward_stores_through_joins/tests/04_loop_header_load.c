int f(int n, int *p) {
  int s = 0;
  int i = 0;
  while (i < n) {
    if (p[1] > i) p[0] = i + 3; else p[0] = i * 2;
    s += p[0];
    i++;
  }
  return s;
}
int main(void) { int a[2] = {0, 4}; return f(9, a); }
