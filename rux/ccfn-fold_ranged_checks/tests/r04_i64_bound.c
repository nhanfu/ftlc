long long widen(long long n) {
    long long s = 0;
    for (long long i = 0; i < 1000; i++) {
        if (i + 1 > 0) s += i;
        if (i < 2000) s += n;
    }
    return s;
}
int main(void) { return (int)(widen(3) & 255); }
