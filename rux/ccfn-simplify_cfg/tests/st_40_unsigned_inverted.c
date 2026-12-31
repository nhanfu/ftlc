int f(unsigned int x) { if (x < 3u) return 0; return 1; }
int main(void) { return f(2u) + f(7u); }
