long f12(long c) {
    int t[2];
    t[0] = 5;
    long x = *(long *)t;
    long r = 0;
    switch (c) {
        case 1: r = 10; break;
        case 2: r = 20; break;
        case 3: r = 30; break;
        default: r = 40; break;
    }
    return x + r;
}
int main(void) { return (int)f12(2); }
