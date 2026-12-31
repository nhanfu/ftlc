unsigned f(const unsigned char* p) { return p[100000] | ((unsigned)p[100001] << 8); }
unsigned char buf[16];
int main(void) { return (int)f(buf); }
