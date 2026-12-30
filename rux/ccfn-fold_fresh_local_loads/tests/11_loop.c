long f11(long n) {
    int t[2];
    t[0] = 1;
    long s = 0;
    long i = 0;
    while (i < n) {
        long x = *(long *)t;
        s += x;
        t[0] = (int)i;
        i++;
    }
    return s;
}
int main(void) { return (int)f11(4); }
