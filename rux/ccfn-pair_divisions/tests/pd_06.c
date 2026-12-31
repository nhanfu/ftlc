int f(int a, int b, int c) { int q = a / b; if (c) return q + (a % b); return q; }
int g(int a, int b, int c) { int q = a / b; int t = 0; if (c > 1) { t = q * 2; if (c > 2) t += a % b; } return t + q; }
unsigned h(unsigned a, unsigned b, int c) { unsigned q = a / b; while (c > 0) { q += a % b; c--; } return q; }
int main(void) { return f(17, 5, 1) + g(9, 2, 3) + (int)h(20, 3, 2); }
