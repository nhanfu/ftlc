long f(long a, long b, int c) { long q = a / b; if (c) { if (c > 1) return q - (a % b); return q * (a % b); } return q; }
int g(int a, int b, int c, int d) { int q = a / b; if (c) { if (d) return q + (a % b) + (c / d); } return q + (c % d); }
int main(void) { return (int)f(50, 7, 2) + g(9, 2, 1, 3); }
