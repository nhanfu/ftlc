unsigned f(unsigned char* p, unsigned char* q) {
  unsigned a = p[0] | ((unsigned)p[1] << 8);
  __builtin_memcpy(q, p + 4, 4);
  return a;
}
unsigned char buf[32];
int main(void) { return (int)f(buf, buf + 16); }
