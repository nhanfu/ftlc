// A bit loop in a function that is not the module's last: the pass moves that
// function's blocks when it adds two, and must still see which values the loop
// makes.
static int f(int x) { int n = 0; while (x > -1) { x <<= 1; n++; } return n; }
static int g(unsigned long x) { int n = 5; while (!(x & 1)) { x >>= 1; n++; } return n; }
int main(int argc, char **argv) { return f(argc + 2) * 2 + g(argc * 8ul); }
