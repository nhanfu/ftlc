unsigned f(const unsigned char* p) { return p[0] | ((unsigned)p[1] << 8) | 0x100; }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
