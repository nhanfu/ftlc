void k1(int *p);
void k2(int *p);
int p8(int a) {
    int y[1];
    int w[1];
    y[0] = a;
    w[0] = a;
    k1(w);
    k2(y);
    w[0] = a + 1;
    y[0] = a + 2;
    return a;
}
int main(void) { return p8(7); }
