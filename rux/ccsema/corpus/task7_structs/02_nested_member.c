struct Inner { int a; int b; };
struct Outer { struct Inner in; int y; };
int main(void) {
    struct Outer o;
    o.in.a = 1;
    o.in.b = 2;
    o.y = 3;
    return o.in.a + o.in.b + o.y;
}
