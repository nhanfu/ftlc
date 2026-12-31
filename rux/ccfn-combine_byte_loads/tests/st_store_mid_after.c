unsigned f(unsigned char* p, unsigned char* q) {
  unsigned a = p[0];
  unsigned b = (unsigned)p[1] << 8;
  q[0] = 5;
  return a | b;
}
unsigned char buf[16];
int main(void) { return (int)f(buf, buf + 8); }
