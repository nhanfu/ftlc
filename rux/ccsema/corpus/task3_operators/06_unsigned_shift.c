unsigned f(unsigned a, int b) { return a >> b; }
int main(void) { return (int)f(256u, 3); }
