int ext(void);
int m1(int a) { return (a >> 31) != 0; }
int m2(long a) { return (a & (long)0x8000000000000000ULL) == 0; }
int m3(unsigned a, unsigned b) { return a - b > a; }
int main(void) { int a = ext(); long b = ext(); unsigned c = ext(); return m1(a) + m2(b) + m3(c, (unsigned)a); }
