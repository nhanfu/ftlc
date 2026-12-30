long a[4096];
long f(void) {
    long s = 0;
    long i = 0;
    for (;;) {
        if (i == 50) break;
        s += a[i * 6];
        i++;
    }
    return s;
}
int main(void) { return (int)f(); }
