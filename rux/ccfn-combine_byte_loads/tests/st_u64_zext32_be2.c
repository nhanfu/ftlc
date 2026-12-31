unsigned long long f(const unsigned char* p) { return ((unsigned long long)(unsigned)p[0] << 8ull) | (unsigned long long)(unsigned)p[1]; }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
