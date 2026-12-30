long strided(long *a, long n) {
    long s = 0;
    for (long i = 5; i != n; i += 3) {
        s += a[i] + a[i - 5];
        if (i + 6 == n) s = s * 2;
    }
    return s;
}

int main(void) { long a[32]; for (int i = 0; i < 32; i++) a[i] = i; return (int)strided(a, 20); }
