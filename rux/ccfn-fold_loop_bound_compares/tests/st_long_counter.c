long ext(void);
long f(long n) {
    long s = 0;
    if (n > 0) {
        for (long i = 0; i < n; i++) {
            if (i < n) s += 3;
            if (i >= 0) s += i;
        }
    }
    return s;
}
int main(void) { return (int)f(ext()); }
