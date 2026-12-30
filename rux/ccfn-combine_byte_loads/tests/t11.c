unsigned h16(const unsigned char* p) { return (p[1] << 8) | p[0]; }
unsigned char buf[16];
int main(void) { return (int)h16(buf); }
