int g3(int n, int a) {
  int s = 1, t = 9;
  if (a > 2) { s = a * 4; goto L; }
  t = a;
L:
  s = s * 2 + t;
  t = t + 1;
  if (s < n) goto L;
  return s - t;
}
int main(int argc, char **argv) { return g3(argc * 30, argc); }
