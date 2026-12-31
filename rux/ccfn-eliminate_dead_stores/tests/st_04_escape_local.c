void keep(int *p);
int s4(int a) {
    int y[1];
    y[0] = a;
    keep(y);
    y[0] = a + 3;
    return a;
}
int main(void) { return s4(7); }
