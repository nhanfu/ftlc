unsigned f(const unsigned char* p, long i) { return ((unsigned)p[i] << 8) | p[i + 1]; }
unsigned char buf[32];
int main(void) { return (int)f(buf, 2); }
