int ext(void);
long h1(long a, long b) { return (a < b) == (a >= b); }
int h2(int a) { return (a & 3) > 5 ? 1 : 2; }
int h3(int a, int b) { return (a < 0) != (b < 0); }
int main(void) { long a = ext(), b = ext(); return (int)h1(a, b) + h2((int)a) + h3((int)a, (int)b); }
