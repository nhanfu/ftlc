int g(int a, int b) {
    int x = 0;
    if (a > 0) x = 3;
    switch (x) {
    case 3: return b + 1;
    case 0: return b - 1;
    default: return b * 7;
    }
}
int main(void) { return g(3, 4); }
