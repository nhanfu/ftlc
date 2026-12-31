int f(int a, int b, int c) { int t; if (a) t = b > 0; else t = c > 0; if (t) return 1; return 2; }
int g(int a, int b) { if (a ? b : 0) return 3; return 4; }
int h(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { int ok = i & 1 ? p[i] > 0 : p[i] < 0; if (ok) s += 2; else s += 3; } return s; }
int main(void) { int q[3] = {1, -2, 3}; return f(1, 1, 0) + g(1, 0) + h(q, 3); }
