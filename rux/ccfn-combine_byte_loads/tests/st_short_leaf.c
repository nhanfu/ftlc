unsigned f(const unsigned char* p) { return p[0] | ((unsigned)p[1] << 8) | ((unsigned)*(const unsigned short*)(p + 2) << 16); }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
