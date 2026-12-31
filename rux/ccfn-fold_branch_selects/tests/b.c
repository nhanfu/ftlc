int f(int a, int b) { int t = a < b ? 1 : 0; return t ? b : a; }
int g(int a, int b) { int t = a < b ? 0 : 1; if (t) return b * 3; return a * 5; }
int h(int a, int x, int y) { int c = a > 3; if (c) { int v = c ? x : y; return v * 2 + h(0, x, y); } return y; }
int k(int a, int x) { int c = a != 0; int v = c ? x : 4; if (c) return v; return v + 9; }
int m(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { int t = p[i] > 0 ? 1 : 0; if (t) s += p[i]; } return s; }
int main(void) { int q[3] = {1, -2, 3}; return f(1, 2) + g(1, 2) + k(1, 2) + m(q, 3); }
