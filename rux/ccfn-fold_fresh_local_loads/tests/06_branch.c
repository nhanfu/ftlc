long f6(long c) {
    int t[2];
    t[0] = 3;
    long r = *(long *)t;
    if (c) {
        t[1] = 4;
    }
    return r;
}
int main(void) { return (int)f6(1); }
