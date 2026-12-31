volatile int sink;
int a(int x) { switch (x) { case -3: sink = 1; break; default: sink = 2; break; } return 0; }
int b(int x) { switch (x) { case 2: case 3: case 4: sink = 5; break; default: sink = 6; break; } return 0; }
int c(long x) { switch (x) { case -5L: sink = 1; break; default: sink = 2; break; } return 0; }
int d(int x) { switch (x) { case 1 ... 3: sink = 1; break; default: sink = 2; break; } return 0; }
int e(unsigned char x) { switch (x) { case 7: sink = 1; break; default: sink = 2; break; } return 0; }
int g(int x) { switch (x) { case 5: sink = 1; break; case 6: sink = 1; break; case 7: sink = 2; break; default: sink = 3; break; } return 0; }
int main(void) { return a(0)+b(0)+c(0)+d(0)+e(0)+g(0); }
