int f(int a, int b) { return (a & 7) ^ 5; }
int g(int a, int b) { int x = a & b; return x ^ (b + 1); }
long h(long a, long b, long c) { return ((a & b) ^ c) + ((c & a) ^ c); }
int main(void) { return f(9, 2) + g(6, 3) + (int)h(3, 5, 6); }
