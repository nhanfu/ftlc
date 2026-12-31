long ext(void);
long f(long n) {
    long s = 0;
    for (long i = 0; i < 1000; i++) {
        if (i < 5000) s += i;
        if (i > -1) s += 2;
    }
    return s + n;
}
int main(void) { return (int)f(ext()); }
