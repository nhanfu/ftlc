unsigned long long f64be(const unsigned char* p) {
  return ((unsigned long long)p[0] << 56) | ((unsigned long long)p[1] << 48) | ((unsigned long long)p[2] << 40) | ((unsigned long long)p[3] << 32) |
         ((unsigned long long)p[4] << 24) | ((unsigned long long)p[5] << 16) | ((unsigned long long)p[6] << 8) | p[7];
}
unsigned char buf[16];
int main(void) { return (int)f64be(buf); }
