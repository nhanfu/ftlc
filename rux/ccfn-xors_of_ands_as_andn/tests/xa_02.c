int f(int a, int b) { int t = a & b; return (t ^ a) + t; }
long g(long a, long b) { return (b ^ (a & b)) * 3; }
unsigned h(unsigned a, unsigned b, unsigned c) { return ((a | c) & b) ^ b; }
int main(void) { return f(12, 10) + (int)g(5, 6) + (int)h(1, 2, 3); }
