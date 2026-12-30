int f(int x, int y) {
  if (y) { }
  if (x) return 1;
  return 0;
}
int main(int argc, char **argv) { return f(argc, 0); }
