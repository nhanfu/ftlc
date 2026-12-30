void g10(long *p) { p[0] = p[0] + 1; }
long f10(void) {
    int t[2];
    t[0] = 5;
    long *p = (long *)t;
    long x = *(long *)t;
    g10(p);
    return x;
}
int main(void) { return (int)f10(); }
