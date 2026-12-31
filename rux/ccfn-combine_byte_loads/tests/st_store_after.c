unsigned f(unsigned char* p, unsigned char* q) {
  unsigned a = p[0] | ((unsigned)p[1] << 8);
  q[0] = 7;
  return a;
}
unsigned char buf[16];
int main(void) { return (int)f(buf, buf + 8); }
