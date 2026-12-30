int main(void) { int *p = (int[4]){[2] = 7, [0] = 3}; return p[2] * 10 + p[0] + p[1]; }
