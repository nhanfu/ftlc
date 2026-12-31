unsigned f(const unsigned char* p, unsigned x) {
  unsigned a = p[0];
  unsigned t = x * 3 + 1;
  return (a | ((unsigned)p[1] << 8)) ^ t;
}
unsigned char buf[16];
int main(void) { return (int)f(buf, 5); }
