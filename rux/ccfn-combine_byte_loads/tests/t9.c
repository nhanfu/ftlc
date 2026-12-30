unsigned f32rev(const unsigned char* p) { return p[3] | (p[2] << 8) | (p[1] << 16) | ((unsigned)p[0] << 24); }
unsigned char buf[16];
int main(void) { return (int)f32rev(buf); }
