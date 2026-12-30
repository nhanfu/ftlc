int f(int a[2][3]) { return a[1][0] * 10 + a[0][2]; }
int main(void) { int a[2][3] = {{1, 2, 3}, {4, 5, 6}}; return f(a); }
