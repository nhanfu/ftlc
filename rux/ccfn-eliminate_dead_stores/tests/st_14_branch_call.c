void keep(int *p);
int p3(int a) {
    int y[1];
    y[0] = a;
    if (a > 4) {
        keep(y);
    }
    y[0] = a + 1;
    return a;
}
int main(void) { return p3(5); }
