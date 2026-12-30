int g(int x, int y) {
  if (x > 3) y = y + 1;
  else y = y + 1;
  return y;
}
int main(int argc, char **argv) { return g(argc, argc * 2); }
