int f(char c, short s) {
    return (c == c) + (s < 0) * 2 + ((c & 1) < 2) * 4;
}
int main(void) { return f(3, -1) & 255; }
