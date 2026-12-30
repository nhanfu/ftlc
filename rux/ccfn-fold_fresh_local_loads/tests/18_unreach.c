long f18(long c) {
    int t[2];
    t[1] = 3;
    long x = *(long *)t;
    if (c) {
        return x;
    }
    return x + c;
    c = 9;
    return c;
}
int main(void) { return (int)f18(0); }
