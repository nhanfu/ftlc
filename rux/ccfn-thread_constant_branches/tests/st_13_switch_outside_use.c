int g(int a, int b) {
    int k = a ? 2 : 7;
    int w = b * 6;
    switch (k) {
    case 2: return w + 1;
    case 7: return w - 1;
    default: return w;
    }
}
int main(void) { return g(3, 4); }
