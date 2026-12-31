unsigned f(const unsigned char* p, long i) { const unsigned char* q = p + i; return q[1] | ((unsigned)q[2] << 8); }
unsigned char buf[16];
int main(void) { return (int)f(buf, 3); }
