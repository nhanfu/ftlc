int f(unsigned a, unsigned b) { return ((a > b) - (a < b)) >= 0; }
int main(void) { return f(1u, 2u); }
