int f(int c, int a, int b) {
    unsigned char x;
    if (c) x = 1; else x = 0;
    return a + (unsigned)x;
}
int main(void) { return f(1, 2, 3); }
