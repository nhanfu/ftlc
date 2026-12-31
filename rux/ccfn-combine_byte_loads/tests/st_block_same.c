unsigned f(const unsigned char* p, int c) {
  if (c) return p[0] | ((unsigned)p[1] << 8);
  return 0;
}
unsigned char buf[16];
int main(void) { return (int)f(buf, 1); }
