int f(int n) {
    int i = 0, s = 0;
    while (i < n) {
        int c = i < 4;
        if (c) {
            if (i < 4) s += 1;
            else s += 2;
        }
        i++;
    }
    return s;
}
int main(void) { return f(9); }
