long f(long *a, long n, int c) { long s = 0; long i = 0; while (i < n) { long old = i; i += 2; if (c) s += a[old + 1]; s += a[old + 3]; } return s; }
int main(void) { long a[8] = {1,2,3,4,5,6,7,8}; return (int)f(a, 6, 1); }
