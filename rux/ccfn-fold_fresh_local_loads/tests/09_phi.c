long f9(long c) {
    int t[2];
    t[0] = 5;
    long x = *(long *)t;
    long y = c ? x : 7;
    return y + 1;
}
int main(void) { return (int)f9(3); }
