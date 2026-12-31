unsigned long long f(const unsigned char* p) {
  return (unsigned long long)(unsigned)p[0] | ((unsigned long long)(unsigned)p[1] << 8ull) | ((unsigned long long)(unsigned)p[2] << 16ull) | ((unsigned long long)(unsigned)p[3] << 24ull);
}
unsigned char buf[16];
int main(void) { return (int)f(buf); }
