unsigned long un4(void) {
  unsigned char b[8];
  b[0] = 1;
  *(unsigned int *)(b + 1) = 0x05060708u;
  b[5] = 6;
  return *(unsigned long *)b;
}
int main(void) { return (int)un4(); }
