int g8(int n, int a, int b) {
  int s = a, t = b, w = 3;
  if (a > b) goto L;
  if (a == 2) goto L;
  s = n + w;
L:
  t = t + s * 2;
  s = s - w;
  if (t & 4) goto L;
  if (s < n) goto L;
  return s + t + w;
}
int main(int argc, char **argv) { return g8(argc * 25, argc + 1, argc); }
