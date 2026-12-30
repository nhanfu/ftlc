long wl(char *a, long n) {
    long s = 0;
    long i = 0;
    while (i + 5 < n) {
        s += a[i + 1];
        i += 1;
    }
    return s;
}
int main(void) { char a[32]; for (int i = 0; i < 32; i++) a[i] = (char)i; return (int)wl(a, 20); }
