struct P { int x; int y; };
struct P make(int x) { return (struct P){x, x + 1}; }
int main(void) { return make(7).y; }
