int g(int a, int c) {
    int k;
    if (a > 0) k = 1;
    else if (c > 0) k = 2;
    else k = 3;
    switch (k) {
    case 1: return 10;
    case 2: return 20;
    default: return 30;
    }
}
int main(void) { return g(3, 4); }
