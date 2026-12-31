void kp(int *p) { (void)p; }
int v4(int a) {
    int y[1];
    y[0] = a;
    kp(y);
    y[0] = a + 1;
    return a;
}
int main(void) { return v4(9); }
