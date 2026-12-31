extern int g(void);
int f(int a, int b, int c, int d) { int k = (a < b) & (c < d); if (k) return g(); return k + 1; }
int h(int a, int b, int c) { int x = a < b; int y = c > 2; if (x | y) return 3 + x; return y; }
int l(int a, int b) { int x = a == b; if (a) { if (x) return 1; return 2; } return x; }
int m(double a, double b, int n) { int s = 0; for (int i = 0; i < n; i++) { if ((a < b) & (i < 5)) s += i; a += 1; } return s; }
int g(void) { return 7; }
int main(void) { return f(1, 2, 3, 4) + h(1, 2, 3) + l(2, 2) + m(0, 3, 9); }
