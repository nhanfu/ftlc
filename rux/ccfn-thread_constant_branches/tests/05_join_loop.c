int g(int n, int b) {
    int s = 0, flag = 0;
    for (int i = 0; i < n; i++) {
        if (i == 3) flag = 1;
        s += b;
        if (flag) s = s * 2;
    }
    return s;
}
int main(void) { return g(3, 4); }
