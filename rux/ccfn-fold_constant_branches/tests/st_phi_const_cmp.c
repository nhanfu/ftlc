int main(int argc, char **argv) {
  int x = 0;
  int y = 1;
  int r = argc;
  if (argc > 2) x = 7;
  if (y > 0) r = r + x;
  else r = r - x;
  return r;
}
