static int g = 3;
int f(void) { return &g == 0 ? 1 : g; }
int main(void) { return f(); }
