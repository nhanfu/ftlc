int mul_range(int n) {
    int s = 0;
    for (int i = 0; i < 16; i++) {
        int m = i * 4;
        if (m < 100) s += m;
        int k = (i << 2) + 1;
        if (k >= 0) s -= k;
    }
    return s + n;
}
int main(void) { return mul_range(1) & 255; }
