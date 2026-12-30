int g[8];
int f(int k) {
  int *p = g;
  int *q = g + 2;
  if (p == q) return *p;
  return *q + k;
}
int main(int argc, char **argv) { return f(argc) & 255; }
