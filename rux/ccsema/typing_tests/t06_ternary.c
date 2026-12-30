long f(int a, char c, unsigned u) {
    return a ? c : u;
}

int g(char a, char b) {
    return a > 0 ? a : b;
}

int main(void) {
    return g(1, 2) + f(1, 2, 3u);
}
