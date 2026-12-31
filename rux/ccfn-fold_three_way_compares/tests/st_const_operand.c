int f(int a) { return ((a > 5) - (a < 5)) == 0; }
int g(int a) { return ((a > 5) - (a < 5)) > 0; }
int main(void) { return f(5) + g(6); }
