int f(int sel, int n, int a) {
  int i = 0, s = 0, t = a;
  if (sel == 1) { s = 5; goto H; }
  if (sel == 2) { s = 5; t = a; goto H; }
  if (sel == 3) { s = 5; goto H; }
  s = 7;
H:
  if (i >= n) return s + t;
  s += i;
  i++;
  goto H;
}
int main(int argc, char **argv) { return f(argc, argc * 4 + 2, argc + 6); }
