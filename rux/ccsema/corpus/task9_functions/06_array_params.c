int sum(int a[], int b[2][3]) { return a[0] + b[1][2]; }
int main(void) { int a[2]; int b[2][3]; a[0] = 1; b[1][2] = 2; return sum(a, b); }
