void keep(int *p);
int p13(int a) {
    int y[2];
    keep(y);
    y[0] = a;
    y[1] = a * 2;
    return a;
}
int main(void) { return p13(1); }
