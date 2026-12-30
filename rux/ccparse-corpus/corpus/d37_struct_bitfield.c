struct B { unsigned a : 3; unsigned b : 5; int c; };
struct B b;
int main(void) { b.a = 1; return b.a; }
