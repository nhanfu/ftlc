int g2(int n, int a, int b) {
  int s = a, t = b;
  if (a > b) goto L;
  if (a == 3) goto L;
  s = n + b;
L:
  t = t + s;
  s = s - 1;
  if (t & 2) goto L;
  if (s < n) goto L;
  return s + t;
}
int main(int argc, char **argv) { return g2(argc * 10, argc + 2, argc); }
