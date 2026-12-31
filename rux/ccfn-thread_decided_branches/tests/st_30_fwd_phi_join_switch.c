int g(int a, int c) {
    int x;
    if (a > 0) x = c;
    else x = 0;
    int r;
    switch (x) {
    case 3: r = 5; break;
    case 4: r = 6; break;
    default: r = 7; break;
    }
    return r + c;
}
int main(void) { return g(3, 4); }
