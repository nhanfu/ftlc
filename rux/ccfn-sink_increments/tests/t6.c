int d[8];
int r(int x, int y) {
  d[0] = x++;
  d[1] = y;
  d[2] = x++;
  d[3] = y * 2;
  d[4] = x;
  return d[0] + d[2];
}
int main(int argc, char **argv) { return r(argc, argc + 1); }
