int f(char c, int n) {
    c += n;
    return c;
}

short g(short s) {
    s = s * 3;
    return s;
}

int main(void) {
    return f(1, 2) + g(3);
}
