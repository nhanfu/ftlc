struct N { int tag; const char *name; };
static const struct N nodes[3] = {{1, "a"}, {2, "bb"}, {3, "ccc"}};
int f(void) { return nodes[2].tag + nodes[1].name[1]; }
int main(void) { return f(); }
