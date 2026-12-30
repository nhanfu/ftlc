int sink;
int f(int n, int *p) {
  int i = 0;
  int t = 0;
  while (i < n) {
    t += p[0];
    if (t & 4) p[0] = t; else p[0] = i;
    i++;
  }
  sink = t;
  return p[0];
}
int main(void) { int a[1] = {1}; return f(6, a); }
