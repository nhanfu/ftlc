long a[4096];
long f(long n) {
    long s = 0;
    long i = 0;
    for (;;) {
        if (i == n) break;
        s += a[i * 10];
        i++;
    }
    return s;
}
int main(void) { return (int)f(40); }
