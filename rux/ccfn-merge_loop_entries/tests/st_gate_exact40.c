int f(int sel, int n) {
  int i = 0, s = 1;
  if (sel == 1) goto H;
  if (sel == 2) { s = 5; goto H; }
  s = 3;
H:
  if (i >= n) return s;
  s = s * 3 + i + 9;
  s = s * 3 + i + 16;
  s = s * 3 + i + 23;
  s = s * 3 + i + 30;
  s = s * 3 + i + 37;
  s = s * 3 + i + 44;
  s ^= i;
  s ^= i;
  s ^= i;
  i++;
  goto H;
}
int main(int argc, char **argv) { return f(argc, argc * 4 + 2); }
