/* no exceptions: exc_flag is -1 and the pass returns the input unchanged */
int f(int x) { return x > 2 ? x - 2 : x + 2; }
int g(int a, int b) { int s = 0; for (int i = 0; i < a; i++) s += f(i) * b; return s; }
int main(void) { return g(5, 3); }
