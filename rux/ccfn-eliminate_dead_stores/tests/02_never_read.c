int g(int a, int b) {
    int t = a * b;
    int buf[4];
    buf[0] = t;
    buf[1] = a;
    return b + 3;
}
int main(void) { return g(2, 5); }
