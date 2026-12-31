void kp(int *p) { p[0] = 0; }
int v2(int a, void (*f)(int *)) {
    int y[1];
    y[0] = a;
    f(0);
    y[0] = a + 1;
    return a;
}
int main(void) { return v2(9, kp); }
