int f(unsigned a, unsigned b) { return ((a > b) - (a < b)) >= 0; }
int g(unsigned a, unsigned b) { return ((a > b) - (a < b)) < 1; }
int h(unsigned a, unsigned b) { return ((a > b) - (a < b)) <= -1; }
int main(void) { return f(1u, 2u) + g(3u, 1u) + h(0u, 4u); }
