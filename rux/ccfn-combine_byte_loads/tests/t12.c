unsigned pairs(const unsigned char* p, unsigned char* q) {
  unsigned a = p[0] | (p[1] << 8);
  unsigned b = ((unsigned)q[2] << 8) | q[3];
  unsigned c = p[4] | (p[5] << 8) | (p[6] << 16) | ((unsigned)p[7] << 24);
  return a + b + c;
}
unsigned char buf[16];
int main(void) { return (int)pairs(buf, buf); }
