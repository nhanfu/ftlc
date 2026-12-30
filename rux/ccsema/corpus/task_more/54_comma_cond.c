int f(int a, int b) { return a * 10 + b; }
int main(void) { int a = 1, b = 2, c = 0; int x = (a = 3, b = 4, c ? a : b); (c = 1) ? (a = 7) : (b = 8); return f((a, b), x); }
