volatile int sink;
int f(unsigned long x) { switch (x) { case 1 ... 18446744073709551615UL: sink = 1; break; default: sink = 2; break; } return 0; }
int main(void) { return f(3); }
