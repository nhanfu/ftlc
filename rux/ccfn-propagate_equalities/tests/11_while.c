int f(int n, int m) {
  int s = 0;
  int i = 0;
  while (i < n) {
    if (i == m) s += m * 2;
    i++;
  }
  return s;
}
int main(int argc, char **argv) { return f(argc, argc + 1) & 255; }
