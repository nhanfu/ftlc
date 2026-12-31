int f(unsigned int x) { if (x < 0x80000000u) return 1; return 0; }
int main(void) { return f(5u); }
