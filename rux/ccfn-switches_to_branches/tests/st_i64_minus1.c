volatile int sink;
int f(long x) { switch (x) { case -1L: sink = 1; break; default: sink = 2; break; } return 0; }
int main(void) { return f(0); }
