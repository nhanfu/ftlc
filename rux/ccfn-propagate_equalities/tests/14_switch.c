int f(int a, int b) {
  switch (a) {
    case 1: if (a == b) return b + 1; return 0;
    case 2: return a * b;
    default: break;
  }
  if (a != b) return b;
  return a - b;
}
int main(int argc, char **argv) { return f(argc, argc + 1) & 255; }
