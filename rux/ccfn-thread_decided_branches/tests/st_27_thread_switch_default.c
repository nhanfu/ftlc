int g(int a, int c, int b) {
    int k;
    if (a > 0) k = 9;
    else if (c > 0) k = 8;
    else k = 9;
    switch (k) {
    case 1: return b;
    case 2: return b + 1;
    default: return b * 3;
    }
}
int main(void) { return g(3, 4, 5); }
