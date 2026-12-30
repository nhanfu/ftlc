long dw(long *a, long n) {
    long s = 0;
    long i = 0;
    do {
        s += a[i] * 3;
        i += 1;
    } while (i + 4 < n);
    return s;
}
int main(void) { long a[32]; for (int i = 0; i < 32; i++) a[i] = i; return (int)dw(a, 20); }
