int isneg(int x) { return x < 0; }
int ispos(int x, int y) {
  if (x == y) return 0;
  return 1;
}
int main(int argc, char **argv) { return isneg(argc) + ispos(argc, 4); }
