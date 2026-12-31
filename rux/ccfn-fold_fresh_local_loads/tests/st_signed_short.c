int f(void) {
    short s[4];
    s[0] = -2;
    s[1] = 3;
    long w = *(long *)s;
    int x = s[0];
    return x + (int)w;
}
int main(void) { return f() & 255; }
