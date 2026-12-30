int main(void) { int a[2]; int (*p)[2] = &a; (*p)[1] = 9; return a[1]; }
