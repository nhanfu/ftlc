void z7(long *p, long *q) { p[0] = 0; p[1] = 0; q[0] = 0; q[1] = 0; }
int main(void) { long a[2] = {1, 2}, b[2] = {3, 4}; z7(a, b); return (int)(a[0] + b[1]); }
