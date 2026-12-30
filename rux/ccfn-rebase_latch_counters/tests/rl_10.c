long dw3(long *a, long *b, long n) {
    long i = 0;
    long t = 0;
    do {
        t += a[i] + b[i];
        i++;
    } while (i + 3 < n);
    return t;
}
int main(void) { long a[32], b[32]; for (int i = 0; i < 32; i++) { a[i] = i; b[i] = 2 * i; } return (int)dw3(a, b, 20); }
