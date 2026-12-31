void keep(int *p);
int p1(int a) {
    int y[1];
    y[0] = a;
    keep(y);
    y[0] = a + 1;
    keep(y);
    y[0] = a + 2;
    return a;
}
int main(void) { return p1(2); }
