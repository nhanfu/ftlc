unsigned g16(unsigned char* p, unsigned char* q) { unsigned a = p[0] | (p[1] << 8); unsigned b = q[0]; return a + b; }
unsigned char buf[16];
int main(void) { return (int)g16(buf, buf + 4); }
