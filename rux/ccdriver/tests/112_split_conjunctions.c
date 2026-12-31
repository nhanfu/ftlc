int f(int a, int b, int c, int d) { if ((a < b) & (c < d)) return 1; return 2; }
int g(int a, int b, int c, int d) { if ((a == b) | (c != d)) return 1; return 2; }
int h(int a, int b, int *p) { int s = 0; for (int i = 0; i < b; i++) if ((i < a) & (p[i] > 0)) s += p[i]; return s; }
int w(int a, int b, int c) { if (((a > 1) | (b > 2)) & (c > 3)) return 4; return 5; }
int main(void) { int q[4] = {1, 2, -3, 4}; return f(1, 2, 3, 4) + g(1, 2, 3, 3) + h(3, 4, q) + w(2, 0, 9); }
