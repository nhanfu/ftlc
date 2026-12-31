unsigned long two(void) {
  unsigned char b[16];
  b[0] = 1;
  *(unsigned int *)(b + 1) = 0x05060708u;
  b[5] = 6;
  b[8] = 9;
  *(unsigned int *)(b + 9) = 0x0d0e0f10u;
  b[13] = 14;
  return *(unsigned long *)b + *(unsigned long *)(b + 8);
}
int main(void) { return (int)two(); }
