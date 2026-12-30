int f(int a, int b) { return ((a > b) - (a < b)) < 2; }
int main(void) { return f(1, 2); }
