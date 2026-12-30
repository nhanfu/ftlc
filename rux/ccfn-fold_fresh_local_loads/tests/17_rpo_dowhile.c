long f17(long c) {
    int t[2];
    t[0] = 6;
    long x = *(long *)t;
    long r = 0;
    do {
        if (c & 1) {
            r += x;
            c >>= 1;
            continue;
        }
        if (c == 0) {
            break;
        }
        c = c - 1;
    } while (1);
    return r;
}
int main(void) { return (int)f17(11); }
