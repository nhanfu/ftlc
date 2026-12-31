int f(int a, int b) { return ((a > b) - (b > a)) == 0; }
int g(int a, int b, int c) { return ((a > b) - (c < a)) == 0; }
int main(void) { return f(1, 2) + g(1, 2, 3); }
