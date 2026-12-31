int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < 8; i++) {
        if (i == 50) s += 1;
        if (i != 50) s += 2;
        if (i + 100 == 3) s += 4;
    }
    return s + n;
}
int main(void) { return f(ext()); }
