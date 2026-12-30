int g9(int n, int a, int b) {
  int s = a, t = b;
  if (a > b) goto L1;
  s = n + 1;
L1:
  s = s + t;
  if (s < n) goto L1;
  if (b > 3) goto L2;
  t = s - 2;
L2:
  t = t * 3 + s;
  if (t & 16) goto L2;
  if (t < n) goto L2;
  return s + t;
}
int main(int argc, char **argv) { return g9(argc * 30, argc + 2, argc); }
