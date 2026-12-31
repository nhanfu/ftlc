int g(int a, int c, int b) {
    int k;
    if (a > 0) k = 1;
    else if (c > 0) k = 2;
    else k = 3;
    switch (k) {
    case 1: return b + 10;
    case 2: return b + 20;
    default: return b + 30;
    }
}
int main(void) { return g(3, 4, 5); }
