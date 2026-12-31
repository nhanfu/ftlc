extern int printf(const char *, ...);
int a(int *p, int n) { int s = 0; for (int i = 0; i < n; i++) s += p[i]; return s; }
long b(long *p, long n) { long s = 0; for (long i = 0; i != n; i += 2) s += p[i]; return s; }
int c(int *p, int n) { int s = 0; for (int i = n; i != 0; i--) s = s * 3 + p[i - 1]; return s; }
unsigned d(unsigned char *p, unsigned n) { unsigned h = 0; for (unsigned i = 0; i < n; i++) h = (h << 5) + h + p[i]; return h; }
int e(int *p, int n, int *out) { int last = -1, i = 0; if (n > 0) do { p[i] += i; last = p[i]; i++; } while (i < n); *out = last; return i + last; }
int main(void) {
  int v[40]; long w[40]; unsigned char t[40]; int o, r = 0;
  for (int i = 0; i < 40; i++) { v[i] = i * 7 % 13; w[i] = i * 3; t[i] = i + 65; }
  for (int n = 0; n <= 32; n++) { r = r * 31 + a(v, n) + (int)b(w, n & ~1) + c(v, n) + (int)d(t, n) + e(v, n, &o) + o; }
  printf("%d\n", r);
  return r & 127;
}
