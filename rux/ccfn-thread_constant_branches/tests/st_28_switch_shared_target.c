int g(int a, int b) {
    int k = a ? 1 : 2;
    switch (k) {
    case 1: return b + 1;
    case 2: return b + 1;
    default: return b;
    }
}
int main(void) { return g(3, 4); }
