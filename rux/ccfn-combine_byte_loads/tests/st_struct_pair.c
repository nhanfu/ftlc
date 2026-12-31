struct P { unsigned tag; unsigned char a[4]; };
unsigned f(const struct P* s) { return s->a[0] | ((unsigned)s->a[1] << 8); }
struct P v;
int main(void) { return (int)f(&v); }
