unsigned long long shl64(unsigned long long x, int n) { return x << n; }
unsigned long long shr64(unsigned long long x, int n) { return x >> n; }
long long sar64(long long x, int n) { return x >> n; }
unsigned mulh(unsigned a, unsigned b) { return (unsigned)(((unsigned long long)a * b) >> 32); }
int main(void) { return (int)shl64(1, 63) ^ (int)shr64(8, 2) ^ (int)sar64(-8, 1) ^ (int)mulh(0xffffffffu, 7u); }
