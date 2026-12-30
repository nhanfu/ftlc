struct B { unsigned a : 5; };
unsigned f(unsigned x) { struct B b; b.a = x; return b.a; }
int main(void) { return f(33) + f(7); }
