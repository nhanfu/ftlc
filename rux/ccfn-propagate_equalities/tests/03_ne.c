int f(int a, int b, int c) {
  int x = a + c;
  int y = b + c;
  if (x != y) return 0;
  return x * y + a;
}
int main(int argc, char **argv) { return f(argc, argc + 2, argc * 3) & 255; }
