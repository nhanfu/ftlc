int f(int a) { int r = 0; switch (a) { case 1: r += 1; case 2: r += 2; break; case 3: r += 4; break; } return r; }
int main(void) { return f(1); }
