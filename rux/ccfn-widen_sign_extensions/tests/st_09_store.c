long g[4];
void f(int a) { g[0] = (long)(a + 5); }
int main(void) { f(3); return (int)g[0]; }
