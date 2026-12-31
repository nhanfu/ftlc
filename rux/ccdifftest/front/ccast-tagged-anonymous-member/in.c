int main(void) { return 0; }
struct A { int m; };
struct B { struct A; char c; };
void f(void) { sizeof(struct B); }
