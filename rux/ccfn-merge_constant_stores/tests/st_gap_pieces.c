unsigned char g(void) {
  unsigned char b[8];
  b[0] = 0xaa; b[1] = 0xbb; b[4] = 0xcc; b[5] = 0xdd;
  return b[1] + b[5];
}
int main(void) { return g(); }
