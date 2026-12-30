int f(int a) {
    int x[2];
    x[0] = a;
    x[0] = a + 1;
    return x[1];
}
int main(void) { return f(3) & 1; }
