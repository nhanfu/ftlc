int f(char c) {
    if (c == 'a') {
        if (c != 'a') return 1;
        if (c < 'b') return 2;
        return 3;
    }
    return 0;
}
int main(void) { return f('a'); }
