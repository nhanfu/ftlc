unsigned f32i(const unsigned char* p, int i) { return p[i] | (p[i+1] << 8) | (p[i+2] << 16) | ((unsigned)p[i+3] << 24); }
unsigned char buf[16];
int main(void) { return (int)f32i(buf, 2); }
