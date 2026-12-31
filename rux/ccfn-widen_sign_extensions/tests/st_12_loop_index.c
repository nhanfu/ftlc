long a[64];
long walk(int *p, int n) { long s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
int main(void) { int b[4] = {1, 2, 3, 4}; return (int)walk(b, 4); }
