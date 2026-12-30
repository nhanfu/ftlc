unsigned char uc(int x) {
  unsigned char c = (unsigned char)x;
  if (c + 1 > 100) return 1;
  if (c + 1 >= 100) return 2;
  if (c - 1 < 50) return 3;
  return 0;
}
int main(int argc, char **argv) { return uc(argc); }
