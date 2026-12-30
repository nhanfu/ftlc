void z3(char *p) {
    long *q = (long *)p;
    for (int i = 0; i < 64; i++) { q[2*i] = 0; q[2*i+1] = 0; }
}
int main(void) { static long a[256]; z3((char *)a); return (int)a[5]; }
