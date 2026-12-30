int f(int a, int b, int k) {
  int x = a;
  if (k > 3) x = b + 1;
  int y = b + 1;
  if (x == y) return x * 7 + y;
  return a - b;
}
int main(int argc, char **argv) { return f(argc, argc + 1, argc * 5) & 255; }
