volatile int sink;
int f(int x) { switch (x) { case 0 ... 2147483647: sink = 1; break; default: sink = 2; break; } return 0; }
int main(void) { return f(3); }
