unsigned h(const unsigned char* p) { return p[1] | ((unsigned)p[2] << 8); }
unsigned f(const unsigned char* p) { return p[0] | ((unsigned)p[1] << 8) | ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24); }
unsigned char buf[16];
int main(void) { return (int)(f(buf) + h(buf)); }
