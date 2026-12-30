long f5(long n) {
    int a[2];
    int b[2];
    a[0] = 11;
    b[1] = (int)n;
    long x = *(long *)a;
    return x + b[1];
}
int main(void) { return (int)f5(4); }
