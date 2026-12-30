long f(long n) {
    long s = 0;
    long i = 0;
    for (;;) {
        if (i >= n) break;
        s = s * 3 + i * 7;
        i++;
    }
    return s;
}
int main(void) { return (int)f(100); }
