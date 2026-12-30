int f(int a, int b, int *p) {
  int x = a ^ 5;
  int y = b ^ 5;
  if (x == y) return *p + x - y;
  return 0;
}
int g_cell;
int main(int argc, char **argv) { return f(argc, argc + 2, &g_cell) & 255; }
