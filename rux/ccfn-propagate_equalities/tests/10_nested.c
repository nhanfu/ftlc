int f(int a, int b, int c) {
  if (a == c) {
    if (c == b) return a + b + c;
    return a;
  }
  return b;
}
int main(int argc, char **argv) { return f(argc, argc + 1, argc + 2) & 255; }
