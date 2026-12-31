unsigned long high(void) {
  unsigned char b[8];
  b[0] = 0x80; b[1] = 0x01; b[2] = 0x02; b[3] = 0x03;
  b[4] = 0xf0; b[5] = 0xe0; b[6] = 0xd0; b[7] = 0x7f;
  return *(unsigned long *)b;
}
int main(void) { return (int)high(); }
