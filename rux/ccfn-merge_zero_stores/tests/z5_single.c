void z5(long *p, long v) { p[0] = 0; p[1] = v; p[2] = 0; }
int main(void) { long a[3] = {1,2,3}; z5(a, 7); return (int)(a[1] + a[2]); }
