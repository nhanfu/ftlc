int g10(int n, int a) {
  int s = 0, i = 0;
  if (a > 1) goto OUT;
  s = 1;
OUT:
  i = i + 1;
  if (i > n) return s;
  s = s * 2 + i;
  if (s & 2) goto OUT;
  if (s < n) goto OUT;
  return s + i;
}
int main(int argc, char **argv) { return g10(argc * 20, argc); }
