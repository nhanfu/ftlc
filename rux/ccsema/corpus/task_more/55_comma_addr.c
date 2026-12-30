int main(void) { int a = 1, b = 2; *(a++, &b) = 9; return a * 10 + b; }
