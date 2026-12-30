int f(char a, short b, unsigned c) {
    return (a && b) || !c;
}

int main(void) {
    return f(1, 2, 3u);
}
