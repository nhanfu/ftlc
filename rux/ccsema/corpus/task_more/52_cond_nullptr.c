int main(void) { int a = 3, b = 4; int c = 0; int *p = c ? &a : 0; return p ? *p : b; }
