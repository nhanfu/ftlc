int ext(void);
long f(int n) {
    long s = 0;
    for (int i = 0; i < 9; i++) {
        long w = (long)i;
        if (w < 20) s += w;
        if (w >= 0) s += 1;
    }
    return s + n;
}
int main(void) { return (int)f(ext()); }
