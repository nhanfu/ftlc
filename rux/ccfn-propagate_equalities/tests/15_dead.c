int f(int a, int b) {
  if (a == b) return a + b;
  return a * b;
  if (a == b) return b * 3;
  return 1;
}
int main(int argc, char **argv) { return f(argc, argc + 2) & 255; }
