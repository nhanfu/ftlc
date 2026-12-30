int sum_small(int n) {
    int s = 0;
    for (int i = 0; i < 10; i++) {
        if (i < 16) s += i;
        if (i >= -4) s += 2;
    }
    return s + n;
}
int main(void) { return sum_small(3) & 255; }
