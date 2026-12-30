long f(long a, long n) {
    long x = a, y = a;
    while (n) {
        x = n;
        y = n;
        n--;
    }
    return x - y;
}
int main(void) { return (int)f(1, 3); }
