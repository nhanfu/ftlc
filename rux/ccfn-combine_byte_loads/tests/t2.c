unsigned f32(const unsigned char* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned)p[3] << 24); }
unsigned char buf[16];
int main(void) { return (int)f32(buf); }
