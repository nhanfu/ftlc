struct Inner { int x; };
struct Outer { struct Inner in; int y; };
struct Outer o;
int main(void) { return o.in.x; }
