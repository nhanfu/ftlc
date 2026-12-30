int f(int a, int b) {
  if (b == a) return b - a + 7;
  return a;
}
int main(int argc, char **argv) { return f(argc, argc + 3) & 255; }
