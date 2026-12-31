void kp(int *p) { (void)p; }
int s19(int a, void (*f)(int *)) {
    int y[1];
    y[0] = a;
    f(y);
    y[0] = a + 1;
    return a;
}
int main(void) { return s19(9, kp); }
