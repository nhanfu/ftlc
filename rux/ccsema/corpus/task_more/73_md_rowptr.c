int main(void) { int a[3][4]; int i, j; int (*p)[4] = a; for (i = 0; i < 3; i++) for (j = 0; j < 4; j++) p[i][j] = i * 4 + j; return p[2][3] + (*(p + 1))[2]; }
