int main(void) { int a[2][3] = {[1][2] = 9, [0][1] = 4}; return a[1][2] * 10 + a[0][1]; }
