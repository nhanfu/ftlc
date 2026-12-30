int f(int a) { int x = a; { int x = 2; a = x; } return x + a; }
int main(void) { return f(3); }
