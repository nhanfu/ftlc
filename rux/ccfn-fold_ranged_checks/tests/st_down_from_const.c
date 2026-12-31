int f(void) {
    int s = 0;
    for (int i = 9; i >= 0; i--) {
        if (i >= 0) s += 3;
        if (i < 0) s += 7;
    }
    return s;
}
int main(void) { return f(); }
