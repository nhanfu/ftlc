unsigned long long f(const unsigned char* p) { return ((unsigned long long)p[0] << 8ull) | p[1]; }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
