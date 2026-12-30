int main(void) { int a = 1, b = 2; int c = 1; *(c ? &a : &b) = 9; return a * 10 + b; }
