int ext(void);
int f(int n) {
    int s = 0;
    if (n > 0) {
        for (int i = 0; n > i; i++) {
            if (n > i) s += 2;
            if (i > n) s += 5;
        }
    }
    return s;
}
int main(void) { return f(ext()); }
