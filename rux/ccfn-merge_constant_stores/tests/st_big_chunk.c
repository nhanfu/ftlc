unsigned long bc(void) {
  unsigned char b[8];
  b[0] = 0x12; b[1] = 0x34; b[2] = 0x56; b[3] = 0x78;
  b[4] = 0x9a; b[5] = 0xbc; b[6] = 0xde; b[7] = 0xf0;
  return *(unsigned long *)b;
}
unsigned int hb(void) {
  unsigned char b[4];
  b[0] = 0x80; b[1] = 0x80; b[2] = 0x80; b[3] = 0x80;
  return *(unsigned int *)b;
}
int main(void) { return (int)(bc() + hb()); }
