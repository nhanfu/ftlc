const char *e = "";
const char *f = "ab";
int g(int x) { return x + (e[0] == 0); }
int main(void) { return g(f[0]); }
