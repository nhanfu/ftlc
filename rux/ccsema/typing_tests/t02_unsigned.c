unsigned f(unsigned x, int y) {
    return x + y;
}

int g(unsigned u) {
    return u == -1;
}

unsigned h(unsigned x) {
    return x * 2;
}

int main(void) {
    return g(f(1, 2)) + h(3);
}
