int f(int a, int b) { return (a & 1) | (b << 1); }
unsigned g(unsigned a, unsigned b) { return (a & 7) | (b << 3); }
long h(long a, long b) { return (a & 3) | (b << 2) | 1; }
int k(int a, int b) { return (a & 255) | (b << 2); }
int main(void) { return f(3, 1) + (int)g(9, 1) + (int)h(5, 6) + k(1, 2); }
