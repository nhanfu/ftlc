unsigned f16(const unsigned char* p) { return p[0] | (p[1] << 8); }
unsigned char buf[16];
int main(void) { return (int)f16(buf); }
