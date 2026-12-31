void keep(int *p);
int p9(int a) {
    int y[4];
    y[1] = a;
    keep(&y[1]);
    y[1] = a + 1;
    y[2] = a + 2;
    return a;
}
int main(void) { return p9(8); }
