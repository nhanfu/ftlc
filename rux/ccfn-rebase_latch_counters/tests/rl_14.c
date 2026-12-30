long nest(char *a, long n) {
    long s = 0;
    long i = 0;
    do {
        long j = 0;
        do {
            s += a[j];
            j += 1;
        } while (j + 2 < n);
        s += a[i];
        i += 1;
    } while (i + 4 < n);
    return s;
}
int main(void) { char a[32]; for (int i = 0; i < 32; i++) a[i] = (char)i; return (int)nest(a, 20); }
