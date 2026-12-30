int g6(int n, int a) {
  int s = 0, k = 5;
  if (a > 0) goto L;
  s = n;
L:
  s = s + k;
  if (s < n) goto L;
  return s;
}
int main(int argc, char **argv) { return g6(argc * 40, argc - 1); }
