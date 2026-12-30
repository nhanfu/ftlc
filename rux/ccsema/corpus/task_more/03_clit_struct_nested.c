struct P { int x; int y; };
struct O { struct P in; int z; };
int main(void) { return ((struct O){{4, 5}, 6}).in.y; }
