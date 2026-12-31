unsigned f(const unsigned char* p) { return p[1] | ((unsigned)p[0] << 8) | ((unsigned)p[3] << 16) | ((unsigned)p[2] << 24); }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
