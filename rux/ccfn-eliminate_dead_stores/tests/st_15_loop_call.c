void keep(int *p);
int p4(int n) {
    int y[2];
    int i;
    for (i = 0; i < n; i++) {
        y[0] = i;
        keep(y);
        y[0] = i + 1;
    }
    return n;
}
int main(void) { return p4(4); }
