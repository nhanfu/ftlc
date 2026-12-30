struct A { char c; unsigned : 8; };
struct B { char c; unsigned : 0; char d; };
int main(void) { return sizeof(struct A) * 10 + sizeof(struct B); }
