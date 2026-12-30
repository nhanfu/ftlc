int main(void) { int a[5] = {[2] = 7, [4] = 9}; return a[2] + a[4] + a[0]; }
