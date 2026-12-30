int g7(int n, int a, int *p) {
  int s = 1, t = 2, u = 9;
  if (a > 3) { s = a; t = 2; goto L; }
  s = 7;
  t = 2;
L:
  s = s + t + p[u & 1];
  if (s < n) goto L;
  return s + u;
}
int main(int argc, char **argv) { int a[2] = {3, 4}; return g7(argc * 60, argc, a); }
