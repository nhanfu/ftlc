long a[64];
long g(void) {
    long s = 0;
    for (int i = 0, j = 9; i < 10; i++, j--) s += a[i] + a[j];
    return s;
}
int main(void) { return (int)g(); }
