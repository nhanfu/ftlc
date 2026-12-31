typedef float v4 __attribute__((vector_size(16)));
struct V { v4 v; };
float k(struct V x) { return x.v[0] + x.v[3]; }
int main(void) { struct V x; x.v[0] = 1.0f; x.v[3] = 2.0f; return (int)k(x); }
