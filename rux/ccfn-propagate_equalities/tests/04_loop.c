int f(int n, int m) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    if (i == m) s += i * m;
  }
  return s;
}
int main(int argc, char **argv) { return f(argc, argc + 1) & 255; }
