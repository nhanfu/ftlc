char f(char c, short s) {
    return c + s;
}

int g(char a, unsigned char b) {
    return a * b - 1;
}

int main(void) {
    return f(1, 2) + g(3, 4);
}
