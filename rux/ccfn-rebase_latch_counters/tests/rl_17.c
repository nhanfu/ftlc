long pick(char *a, long n, long k) {
    long s = 0;
    long i = 0;
    do {
        if (i == k) s += 100;
        s += a[i];
        i += 1;
    } while (i + 4 < n);
    return s;
}
int main(void) { char a[32]; for (int i = 0; i < 32; i++) a[i] = (char)i; return (int)pick(a, 20, 3); }
