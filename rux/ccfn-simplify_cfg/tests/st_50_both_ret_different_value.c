int f(int c, int x, int y) { if (c) return x; else return y; }
int main(void) { return f(1, 5, 6) + f(0, 6, 7); }
