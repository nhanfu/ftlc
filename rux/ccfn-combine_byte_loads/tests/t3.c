unsigned f32be(const unsigned char* p) { return ((unsigned)p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3]; }
unsigned char buf[16];
int main(void) { return (int)f32be(buf); }
