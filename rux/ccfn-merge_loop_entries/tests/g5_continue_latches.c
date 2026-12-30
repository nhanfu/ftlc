int g5(int n, int a) {
  int s = 2, c = 0;
  if (a & 4) goto L;
  s = a;
L:
  c++;
  if (s & 8) { s = s + 3; goto L; }
  s = s * 2 + c;
  if (s < n) goto L;
  return s + c;
}
int main(int argc, char **argv) { return g5(argc * 50, argc); }
