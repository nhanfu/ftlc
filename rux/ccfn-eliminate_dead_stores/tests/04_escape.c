void sink(int *p);
int k(int a) {
    int w[2];
    w[0] = a;
    sink(w);
    w[0] = a * 3;
    return w[0];
}
int main(void) { return k(2); }
