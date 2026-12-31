long f(int x) { return (long)(x * 4); }
long g(int x) { return ((long)x << 1) * 4; }
long h(int *a, int n) { long s = 0; for (int i = 0; i < n; i++) s += a[i] * 8; return s; }
int main(void) { int a[3] = {1,2,3}; return (int)(f(3) + g(4) + h(a, 3)); }
