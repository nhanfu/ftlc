unsigned f(const unsigned char* p) { return p[0x7ffffff0] | ((unsigned)p[0x7ffffff1] << 8) | ((unsigned)p[0x7ffffff2] << 16) | ((unsigned)p[0x7ffffff3] << 24); }
unsigned char buf[16];
int main(void) { return (int)f(buf - 0x7ffffff0); }
