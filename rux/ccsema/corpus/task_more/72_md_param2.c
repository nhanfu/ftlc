int sum(int a[][3], int n) { int i, s = 0; for (i = 0; i < n; i++) s += a[i][2]; return s; }
int main(void) { int a[2][3] = {{1, 2, 3}, {4, 5, 6}}; return sum(a, 2); }
