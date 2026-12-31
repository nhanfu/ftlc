int f(int a, int b) { int m = a & 3; return m | (b << 2); }
int g(int a, int b, int c) { int m = (a & 1) + (b & 1); return (m | (c << 1)) + ((a & 2) | (c << 2)); }
int main(void) { return f(7, 1) + g(3, 2, 1); }
