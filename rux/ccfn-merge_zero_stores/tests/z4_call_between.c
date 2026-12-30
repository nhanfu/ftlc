extern void touch(long *);
void z4(long *p) { p[0] = 0; p[1] = 0; touch(p); p[2] = 0; p[3] = 0; }
int main(void) { long a[4] = {1,2,3,4}; z4(a); return (int)a[0]; }
