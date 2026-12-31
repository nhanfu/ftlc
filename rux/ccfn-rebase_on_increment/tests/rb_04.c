long f(long *a, long n, long c) { long s = 0; long i = 0; while (i < n) { long old = i; i += 1; if (c > 2) { s += a[old + 2]; if (c > 3) s += a[old + 4]; } s += a[old]; } return s; }
int main(void) { long a[9] = {1,2,3,4,5,6,7,8,9}; return (int)f(a, 5, 4); }
