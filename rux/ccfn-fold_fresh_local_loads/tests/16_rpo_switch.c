long f16(long c) {
    int t[2];
    t[0] = 6;
    long acc = 0;
    switch (c) {
        default: acc = 1; break;
        case 4: acc = 4;
        case 5: acc = acc + *(long *)t; break;
        case 9: return 9;
    }
    if (c > 2) {
        acc = acc + *(long *)t;
    }
    return acc;
}
int main(void) { return (int)f16(5); }
