int f(int sel, int k, int n) {
  int i = 0, s = sel, t = k;
  if (sel > 2) goto H;
  if (sel > 1) { s = 3; goto H; }
  t = 11;
H:
  if (i >= n) return s + t;
  s = s * 2 + i;
  i++;
  goto H;
}
int main(int argc, char **argv) { return f(argc, argc + 40, argc * 5 + 3); }
