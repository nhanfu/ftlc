volatile int sink;
int f(int x) { switch (x) { case -2147483648: sink = 1; break; default: sink = 2; break; } return 0; }
int g(int x) { switch (x) { case 2147483647: sink = 1; break; default: sink = 2; break; } return 0; }
int main(void) { return f(0) + g(0); }
