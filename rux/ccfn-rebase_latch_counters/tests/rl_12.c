long sum2(char *a, long n) {
    long s = 0;
    long i = 0;
    do {
        s += a[i + 2];
        i += 1;
    } while (i + 3 != n);
    return s;
}
int main(void) { char a[32]; for (int i = 0; i < 32; i++) a[i] = (char)i; return (int)sum2(a, 20); }
