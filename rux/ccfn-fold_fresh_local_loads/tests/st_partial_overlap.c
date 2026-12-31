long f(void) {
    char b[8];
    b[0] = 1; b[1] = 2; b[2] = 3; b[3] = 4;
    int lo = *(int *)b;
    long wide = *(long *)b;
    return lo + (int)wide;
}
int main(void) { return (int)f() & 255; }
