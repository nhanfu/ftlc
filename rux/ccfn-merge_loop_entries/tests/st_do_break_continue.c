int f(int sel, int n) {
  int i = sel, s = 0;
  if (sel < 0) goto D;
  if (sel == 0) { i = n; goto D; }
  i = 1;
D:
  i += 2;
  if (i & 4) goto C;
  s += i;
  if (s > 100) goto X;
  s ^= i << 1;
C:
  if (i < n) goto D;
X:
  return s;
}
int main(int argc, char **argv) { return f(argc - 2, argc * 9 + 1); }
