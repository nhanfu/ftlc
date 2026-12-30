int g(int a, int b) {
    int x;
    if (a > 3)
        x = 2;
    else
        x = 5;
    switch (x) {
    case 2: return b + 7;
    case 5: return b * 3;
    default: return b - 1;
    }
}
int main(void) { return g(3, 4); }
