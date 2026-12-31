int g(int a, int b) {
    int k = a ? -5 : 5;
    switch (k) {
    case -5: return b + 1;
    case 5: return b + 2;
    default: return b * 4;
    }
}
int main(void) { return g(3, 4); }
