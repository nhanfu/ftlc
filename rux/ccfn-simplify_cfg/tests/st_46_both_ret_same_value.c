int f(int c, int x) { if (c) return x; else return x; }
int main(void) { return f(1, 5) + f(0, 6); }
