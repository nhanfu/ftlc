long f(void) {
    int a[2];
    int b[2];
    a[0] = 5; b[0] = 6;
    long x = *(long *)a;
    long y = *(long *)b;
    return x + y;
}
int main(void) { return (int)f() & 255; }
