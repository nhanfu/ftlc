unsigned long long f(const unsigned char* p) {
  return ((unsigned long long)(unsigned)p[0] << 24ull) | ((unsigned long long)(unsigned)p[1] << 16ull) | ((unsigned long long)(unsigned)p[2] << 8ull) | (unsigned long long)(unsigned)p[3];
}
unsigned char buf[16];
int main(void) { return (int)f(buf); }
