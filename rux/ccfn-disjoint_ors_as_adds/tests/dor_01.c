int f(int a, int b) { return (a & 3) | (b << 2); }
int g(unsigned a, unsigned b) { return ((a & 15) | (b << 4)) + 1; }
long h(long a, long b) { return (a & 7) | (b << 3); }
int main(void) { return f(5, 6) + (int)g(9, 2) + (int)h(1, 2); }
