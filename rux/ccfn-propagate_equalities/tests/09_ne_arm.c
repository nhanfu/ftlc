int f(int a, int b) {
  if (a != b) return a;
  return a * 3 + b;
}
int main(int argc, char **argv) { return f(argc, argc + 3) & 255; }
