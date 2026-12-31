int g(int a, int b) {
    int k;
    if (a > 3) k = 9;
    else k = 100;
    switch (k) {
    case 9: return b + 1;
    case 10: return b + 2;
    default: return b * 4;
    }
}
int main(void) { return g(3, 4); }
