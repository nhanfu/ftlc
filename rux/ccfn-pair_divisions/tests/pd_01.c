int f(int a, int b, int c) { int q = 0; if (c) q = a / b; return q + a % b; }
unsigned g(unsigned a, unsigned b, int c) { unsigned r = 0; if (c > 1) r = a / b; return r + (a % b) + (a / b); }
long h(long a, long b, int c) { long s = 0; if (c) s = a % b; return s + a / b; }
int main(void) { return f(7, 2, 1) + (int)g(9, 4, 2) + (int)h(10, 3, 1); }
