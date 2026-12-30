int f(char a, unsigned b) {
    return a < b;
}

int g(long a, int b) {
    return a == b;
}

int main(void) {
    return f(1, 2u) + g(3, 4);
}
