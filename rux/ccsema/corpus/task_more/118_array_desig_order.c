int main(void) { int a[5] = {[3] = 8, [1] = 4, 5, [0] = 2}; return a[0] + a[1] + a[2] + a[3] + a[4]; }
