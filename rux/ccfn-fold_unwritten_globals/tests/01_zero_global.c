static int g;
int f(void) { return g; }
static const int table[4] = {10, 20, 30, 40};
int h(void) { return table[1] + table[3]; }
int main(void) { return f() + h(); }
