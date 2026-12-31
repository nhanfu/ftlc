volatile int sink;
int p(int x) { switch (x) { case 0 ... 2: sink = 1; break; default: sink = 2; break; } return 0; }
int q(long x) { switch (x) { case 1000 ... 1005: sink = 1; break; default: sink = 2; break; } return 0; }
int r(int x) { switch (x + 1) { case -123: sink = 1; break; default: sink = 2; break; } return 0; }
int s(long x) { switch (x) { case -1234567890123L: sink = 1; break; default: sink = 2; break; } return 0; }
int t(int x) { switch (x) { case 0: sink = 1; break; default: sink = 2; break; } return 0; }
int main(void) { return p(0) + q(0) + r(0) + s(0) + t(0); }
