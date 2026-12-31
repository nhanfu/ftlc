long f(long *a, long n) { long s = 0; long i = 0; while (i < n) { long old = i; i += 3; s += a[old + 1] + a[old + 2]; } return s; }
long g(long *a, long n, long m) { long s = 0; long i = 0; do { long p = i; i = i + 1; s += a[p + 5]; s += a[p + 2]; } while (i < n && m); return s; }
int main(void) { long a[10] = {1,2,3,4,5,6,7,8,9,10}; return (int)(f(a, 6) + g(a, 4, 1)); }
