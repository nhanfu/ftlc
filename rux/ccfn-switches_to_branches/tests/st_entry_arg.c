volatile int sink;
int f(long x) { switch (x) { case 10 ... 20: sink = 1; break; default: sink = 2; break; } return 0; }
int main(void) { return f(0); }
