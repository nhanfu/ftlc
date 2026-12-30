int ext(void);
int q1(int x) { return (x & 0xF0) == x; }
int q2(int a, int b) { return (a < 0) == (b < 0); }
int q3(int a, int b) { return (a < 0) != (b < 0); }
long q4(long a, long b) { return (a >= 0) == (b >= 0); }
int main(void) { int a = ext(), b = ext(); long c = ext(); return q1(a) + q2(a, b) + q3(b, a) + (int)q4(c, c + 1); }
