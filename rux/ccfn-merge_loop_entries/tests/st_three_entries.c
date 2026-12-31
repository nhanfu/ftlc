int f(int sel, int n) {
  int i = 0, s = 0;
  if (sel == 1) goto H;
  if (sel == 2) { i = 5; s = 7; goto H; }
  if (sel == 3) { i = 9; goto H; }
  s = 1;
H:
  if (i >= n) return s;
  s += i * 3;
  i++;
  goto H;
}
int main(int argc, char **argv) { return f(argc, argc * 4 + 2); }
