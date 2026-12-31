long a[64];
long g(void) {
    long s = 0;
    for (int i = 0; i < 10; i++) {
        a[i] = i * 2;
        s += a[i];
    }
    return s;
}
int main(void) { return (int)g(); }
