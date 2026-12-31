long f(long x) {
    long y = x & 0x7fffffff;
    return (y >= 0) + (y < 0) * 2 + ((y & 1) < 0) * 4;
}
int main(void) { return (int)f(-5) & 255; }
