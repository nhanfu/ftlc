struct B { _Bool x : 1; } b;
int f(void) { b.x = 1; return b.x == 1; }
int main(void) { return f(); }
