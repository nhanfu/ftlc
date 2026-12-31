unsigned long long f(const unsigned char* p) {
  return ((unsigned long long)p[0] << 24ull) | ((unsigned long long)p[1] << 16ull) | ((unsigned long long)p[2] << 8ull) | p[3];
}
unsigned char buf[16];
int main(void) { return (int)f(buf); }
