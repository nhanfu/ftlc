long f3(long x) {
    short s[4];
    s[0] = -3;
    s[1] = 5;
    long r = *(long *)s;
    return r + x;
}
int main(void) { return (int)f3(2); }
