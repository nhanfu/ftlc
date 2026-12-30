int f(int n) { int s = 0; for (int i = 0; i < n; i++) { switch (i % 3) { case 0: s += 1; break; case 1: continue; default: s += 10; } s += 100; } return s; }
int main(void) { return f(5); }
