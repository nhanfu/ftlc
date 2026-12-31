void set(int *p) { *p = 1; }
int m(int a) {
    int y[2];
    y[0] = a;
    y[1] = a * 2;
    return a;
}
int main(void) { set(0); return m(4); }
