int f(int x) { int c = x < 3; if (c) return 1; return 0; }
int main(void) { return f(2) + f(7); }
