int g(int a, int b, int c) {
  int r = 0;
  if (a == b) {
    r = a + b;
    if (b == c) r = r * c;
  }
  return r + a - c;
}
int main(int argc, char **argv) { return g(argc, argc + 1, argc + 2) & 255; }
