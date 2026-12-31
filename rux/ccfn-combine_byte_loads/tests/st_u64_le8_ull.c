unsigned long long f(const unsigned char* p) {
  return (unsigned long long)p[0] | ((unsigned long long)p[1] << 8ull) | ((unsigned long long)p[2] << 16ull) | ((unsigned long long)p[3] << 24ull) | ((unsigned long long)p[4] << 32ull) | ((unsigned long long)p[5] << 40ull) | ((unsigned long long)p[6] << 48ull) | ((unsigned long long)p[7] << 56ull);
}
unsigned char buf[16];
int main(void) { return (int)f(buf); }
