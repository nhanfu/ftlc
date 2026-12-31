int f(unsigned int x) { if (x < 3u) return 1; return 0; }
int main(void) { return f(2u) + f(7u); }
