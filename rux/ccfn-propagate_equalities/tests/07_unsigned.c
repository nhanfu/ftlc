unsigned f(unsigned a, unsigned b, unsigned c) {
  unsigned x = a * c;
  unsigned y = b * c;
  if (x == y) return (x >> 1) + y;
  return a;
}
int main(int argc, char **argv) { return (int)f(argc, argc + 1, argc * 2) & 255; }
