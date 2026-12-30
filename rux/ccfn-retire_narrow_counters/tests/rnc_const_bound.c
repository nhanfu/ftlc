long g(long k) {
    long s = 0; long j = 0; int i = 0;
    do { j++; s += j * k; i++; } while (i < 100);
    return s;
}
int main(void) { return (int)g(3); }
