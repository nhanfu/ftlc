long g(int x) { return ((long)x << 1) * 4; }
long h(int x) { return ((long)x << 2) << 1; }
long k(int x, int y) { return (((long)x << 1) * 8) + ((long)y << 3); }
int main(void) { return (int)(g(3) + h(5) + k(2, 7)); }
