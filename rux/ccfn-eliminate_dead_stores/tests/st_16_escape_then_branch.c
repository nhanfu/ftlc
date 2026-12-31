void keep(int *p);
int p6(int a) {
    int y[1];
    y[0] = a;
    keep(y);
    if (a > 2) {
        y[0] = 1;
    } else {
        y[0] = 2;
    }
    return a;
}
int main(void) { return p6(3); }
