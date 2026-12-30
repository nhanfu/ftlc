int f(int a, int b) {
  if (a == b) return a * b + 1;
  return a - b;
}
int main(int argc, char **argv) { return f(argc, argc + 2) & 255; }
