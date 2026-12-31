unsigned long long f(const unsigned char* p) {
  return ((unsigned long long)p[0] << 56ull) | ((unsigned long long)p[1] << 48ull) | ((unsigned long long)p[2] << 40ull) | ((unsigned long long)p[3] << 32ull) | ((unsigned long long)p[4] << 24ull) | ((unsigned long long)p[5] << 16ull) | ((unsigned long long)p[6] << 8ull) | p[7];
}
unsigned char buf[16];
int main(void) { return (int)f(buf); }
