long lp(char *a, long n) {
    long s = 0;
    long i = 0;
    do {
        s += a[i + 1];
        i += 1;
    } while (i + 4 < n);
    return s;
}
int main(void) { char a[32]; for (int i = 0; i < 32; i++) a[i] = (char)i; return (int)lp(a, 20); }
