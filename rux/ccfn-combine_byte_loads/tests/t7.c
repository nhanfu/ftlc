unsigned f16be(const unsigned char* p) { return ((unsigned)p[0] << 8) | p[1]; }
unsigned char buf[16];
int main(void) { return (int)f16be(buf); }
