long f(void) {
    char b[8];
    b[0] = 1; b[1] = 2;
    b[0] = 9;
    short s = *(short *)b;
    long w = *(long *)b;
    return s + w;
}
int main(void) { return (int)f() & 255; }
