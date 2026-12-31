long f(long a, long b, int n) {
    long x = a, y = a;
    while (n > 0) {
        x = b;
        y = b;
        n--;
    }
    return x + y;
}
int main(void) { return (int)f(1, 2, 3); }
