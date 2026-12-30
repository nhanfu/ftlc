int g;
int f(void) { return g; }
void set(int v) { g = v; }
int main(int c) { if (c) set(1); return f(); }
