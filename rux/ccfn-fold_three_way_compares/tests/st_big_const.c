int f(unsigned a, unsigned b) { return ((a > b) - (a < b)) == 1; }
int g(int a, int b) { return ((a > b) - (a < b)) < 2147483647; }
int main(void) { return f(3u, 1u) + g(1, 2); }
