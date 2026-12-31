int ext(void);
int f(int n) {
    int s = 0;
    for (int i = 0; i < 12; i++) {
        unsigned long u = (unsigned long)(unsigned)i;
        if (u < 100) s += 1;
    }
    return s + n;
}
int main(void) { return f(ext()); }
