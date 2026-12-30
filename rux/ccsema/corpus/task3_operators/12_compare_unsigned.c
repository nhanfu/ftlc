int f(unsigned a, unsigned b) { return a < b; }
int main(void) { return f(1u, 4294967295u); }
