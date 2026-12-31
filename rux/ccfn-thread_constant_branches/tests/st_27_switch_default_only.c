int g(int a, int b) {
    int k = a ? 3 : 4;
    int w = b + 2;
    switch (k) {
    case 1: return w;
    case 2: return w + 1;
    default: return w * 2;
    }
}
int main(void) { return g(3, 4); }
