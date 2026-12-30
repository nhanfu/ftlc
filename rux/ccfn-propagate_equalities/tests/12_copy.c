int f(int a, int b) {
  int x = a;
  if (x == b) return x * b;
  return 0;
}
int main(int argc, char **argv) { return f(argc, argc + 4) & 255; }
