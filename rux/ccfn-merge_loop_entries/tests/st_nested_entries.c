int f(int m, int n) {
  int s = 0;
  for (int o = 0; o < m; o++) {
    int j = o;
    if (o == 1) goto H;
    if (o == 2) { j = 4; goto H; }
    j = -1;
  H:
    if (j >= n) continue;
    s += j;
    j += 3;
    goto H;
  }
  return s;
}
int main(int argc, char **argv) { return f(argc + 2, argc * 6 + 5); }
