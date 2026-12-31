int f(int a, int b, int c) { int m = (a & c); int r = (m ^ c) ^ a; return r + m; }
long g(long a, long b) { long t = (a & b); return t ^ b ^ a; }
int k(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) { int v = (p[i] & p[i + 1]) ^ p[i + 1]; s += v; } return s; }
int main(void) { int p[4] = {5, 6, 7, 8}; return f(3, 4, 5) + (int)g(9, 10) + k(p, 3); }
