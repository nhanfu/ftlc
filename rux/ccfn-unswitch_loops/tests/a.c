int a(int *p, int n, int mode) { int s = 0; for (int i = 0; i < n; i++) { if (mode) { s += p[i]; p[i] = 1; } else { s -= p[i]; p[i] = 2; } } return s; }
int b(int *p, int n, int k) { int s = 0, i = 0; while (i < n) { if (k > 3) { p[i] += k; } s += p[i]; i++; } return s; }
int c(int *p, int n, int x, int y) { int s = 0; for (int i = 0; i < n; i++) { s += p[i]; if (x == y) p[i] = s; else p[i] = -s; } return s; }
int d(int *p, int n, int f) { int last = 0; for (int i = 0; i < n; i++) { if (f & 1) { p[i] = i; last = i; } else p[i] = 0; } return last; }
int main(void) { int v[6] = {1,2,3,4,5,6}; int r = a(v, 6, 1) + a(v, 6, 0) + b(v, 6, 5) + b(v, 6, 1) + c(v, 6, 2, 2) + c(v, 6, 1, 2) + d(v, 6, 1) + d(v, 6, 0); return r & 127; }
