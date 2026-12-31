int f(int a, int n) {
  int i = 0, s = a;
  if (a & 1) goto H;
  i = 2;
H:
  if (i >= n) return s;
  if (i & 2) { s += i; i += 2; goto H; }
  s ^= i;
  i++;
  goto H;
}
int main(int argc, char **argv) { return f(argc * 3, argc * 7 + 4); }
