int g1(int n, int a) {
  int s = 0;
  if (a > 0) goto L;
  s = n * 2;
L:
  s = s + 2;
  if (s < n) goto L;
  return s;
}
int main(int argc, char **argv) { return g1(argc * 9, argc - 1); }
