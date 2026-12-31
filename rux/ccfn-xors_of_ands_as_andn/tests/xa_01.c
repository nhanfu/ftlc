int f(int a, int b) { return (a & b) ^ b; }
long g(long a, long b) { return (a & b) ^ b; }
int h(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += (p[i] & p[i+1]) ^ p[i+1]; return s; }
int main(void) { int p[4] = {1,2,3,4}; return f(5, 6) + (int)g(7, 8) + h(p, 3); }
