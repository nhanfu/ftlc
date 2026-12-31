long f(int *a, int n) { long s = 0; for (int i = 0; i < n; i++) s += a[i] * 4; return s; }
long g(int x) { return (long)(x * 2) * 4; }
long h(int x, int y) { return (long)(x * 8) + (long)(y * 16); }
int main(void) { int a[3] = {1,2,3}; return (int)(f(a, 3) + g(2) + h(1, 2)); }
