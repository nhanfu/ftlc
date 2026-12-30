int f(char c, long n) {
    return c << n;
}

long g(short s) {
    return s >> 2;
}

int main(void) {
    return f(1, 2) + g(4);
}
