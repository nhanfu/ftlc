int f(int x) { int r = 0; switch (3) { case 1: r = 1; break; case 2: r = 2; case 3: r = 3; break; default: r = 9; } return r + x; }
int main(void) { return f(1); }
