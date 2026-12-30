char f(int x) {
    char c;
    c = x;
    return c;
}

long g(int x) {
    long y;
    y = x;
    return y;
}

int main(void) {
    return f(300) + g(5);
}
