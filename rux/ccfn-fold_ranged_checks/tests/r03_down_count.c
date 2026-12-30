int down(int n) {
    int s = 0;
    for (int i = 20; i > 0; i--) {
        if (i >= 0) s += i;
        if (i > -1) s ^= 3;
    }
    return s + n;
}
int main(void) { return down(3) & 255; }
