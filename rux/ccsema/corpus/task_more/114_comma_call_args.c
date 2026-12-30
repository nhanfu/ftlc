int f(int a, int b, int c) { return a * 100 + b * 10 + c; }
int main(void) { int x = 1; return f((x++, x), (x += 2, x), x++); }
