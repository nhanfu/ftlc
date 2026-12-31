unsigned f(const unsigned char* p, const unsigned char* q, int c) {
  unsigned a = p[0] | ((unsigned)p[1] << 8);
  if (c) {
    unsigned b = q[2] | ((unsigned)q[3] << 8);
    unsigned d = q[4] | ((unsigned)q[5] << 8) | ((unsigned)q[6] << 16) | ((unsigned)q[7] << 24);
    a += b + d;
  }
  return a + (p[8] | ((unsigned)p[9] << 8));
}
unsigned char buf[32];
int main(void) { return (int)f(buf, buf + 8, 1); }
