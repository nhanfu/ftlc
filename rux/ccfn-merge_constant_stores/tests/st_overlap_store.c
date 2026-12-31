int ov(void) {
  unsigned char b[4];
  *(unsigned int *)b = 0x11223344u;
  b[1] = 0x99;
  return b[0] + b[1];
}
int main(void) { return ov(); }
