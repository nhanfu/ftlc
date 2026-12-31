unsigned f(const unsigned char* p) { return 0 | (p[0] | (0 | ((unsigned)p[1] << 8 | (0 | ((unsigned)p[2] << 16 | (0 | (0 | ((unsigned)p[3] << 24 | 0)))))))); }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
