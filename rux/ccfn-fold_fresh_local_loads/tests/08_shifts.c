long f8(void) {
    int t[2];
    t[0] = -64;
    long x = *(long *)t;
    return (x >> 3) + (x << 2) + (x & 240) + (x | 1) + (x ^ 5);
}
int main(void) { return (int)(f8() & 127); }
