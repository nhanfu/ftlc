extern int p(int), q(int);
int f(int a, int b) { int t; if (a) t = p(b); else t = q(b); if (t) return 1; return 2; }
int g(int a, int b) { _Bool t = 0; if (a > 0) { p(1); t = b > 0; } else if (a < -3) t = 1; else { q(2); t = b == 0; } if (t) return p(7); return q(8); }
int p(int x) { return x & 1; }
int q(int x) { return x - 1; }
int main(void) { return f(1, 1) + f(0, 1) + g(1, 2) + g(-5, 0) + g(0, 0); }
