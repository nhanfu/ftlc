long a[4096];
long f(int n) {
    long s = 0;
    for (int i = 0; i < n; i++) {
        s += a[i * 8];
    }
    return s;
}
int main(void) { return (int)f(100); }
