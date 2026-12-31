int printf(const char *fmt, ...);
#define N 203
signed char sb[N], tb[N], rb[N];
unsigned char ub[N], vb[N], wb[N];
short sh[N], th[N], rh[N];
unsigned short uh[N], vh[N], wh[N];
int si[N], ti[N], ri[N];
unsigned ui[N], vi[N], wi[N];
long long sl[N], tl[N], rl[N];
#define SUM(a) do { unsigned long long s = 0; for (int i = 0; i < N; i++) s = s * 31 + (unsigned long long)a[i]; printf("%llu\n", s); } while (0)
#define LOOP(r, expr) do { for (int i = 0; i < N; i++) r[i] = (expr); SUM(r); } while (0)
__attribute__((noinline)) void init(void) {
  for (int i = 0; i < N; i++) {
    int k = i * 7919 + 13;
    sb[i] = (signed char)(k * 3); tb[i] = (signed char)(k * 11 - 90);
    ub[i] = (unsigned char)(k * 5); vb[i] = (unsigned char)(k * 13 + 7);
    sh[i] = (short)(k * 331); th[i] = (short)(k * 977 - 30000);
    uh[i] = (unsigned short)(k * 211); vh[i] = (unsigned short)(k * 89 + 3);
    si[i] = k * 65599 - 1000000; ti[i] = k * 40503 + 17;
    ui[i] = (unsigned)k * 2654435761u; vi[i] = (unsigned)k * 40503u;
    sl[i] = (long long)k * 1000000007ll - 5000000000ll; tl[i] = (long long)k * 998244353ll;
  }
}
__attribute__((noinline)) void bytes(void) {
  LOOP(rb, sb[i] + tb[i]); LOOP(rb, sb[i] - tb[i]);
  LOOP(rb, sb[i] < tb[i] ? sb[i] : tb[i]); LOOP(rb, sb[i] > tb[i] ? sb[i] : tb[i]);
  LOOP(wb, ub[i] < vb[i] ? ub[i] : vb[i]); LOOP(wb, ub[i] > vb[i] ? ub[i] : vb[i]);
  LOOP(wb, ub[i] + vb[i] > 255 ? 255 : ub[i] + vb[i]); LOOP(wb, ub[i] > vb[i] ? ub[i] - vb[i] : 0);
  LOOP(wb, (ub[i] + vb[i] + 1) >> 1); LOOP(wb, ub[i] >> 3); LOOP(wb, (unsigned char)(ub[i] << 2));
  LOOP(rb, sb[i] >> 2); LOOP(wb, ub[i] == vb[i] ? 1 : 2); LOOP(rb, sb[i] > tb[i] ? 3 : -3);
  LOOP(rb, sb[i] < 0 ? -sb[i] : sb[i]); LOOP(wb, ub[i] & vb[i]); LOOP(wb, ub[i] | vb[i]); LOOP(wb, ub[i] ^ vb[i]);
  LOOP(wb, ub[i] & ~vb[i]);
}
__attribute__((noinline)) void halves(void) {
  LOOP(rh, sh[i] + th[i]); LOOP(rh, sh[i] * th[i]); LOOP(rh, (sh[i] * th[i]) >> 16);
  LOOP(wh, ((unsigned)uh[i] * vh[i]) >> 16);
  LOOP(rh, sh[i] < th[i] ? sh[i] : th[i]); LOOP(wh, uh[i] > vh[i] ? uh[i] : vh[i]);
  LOOP(rh, sh[i] >> 5); LOOP(wh, uh[i] >> 5); LOOP(wh, (unsigned short)(uh[i] << 7));
  LOOP(rh, sh[i] + th[i] > 32767 ? 32767 : sh[i] + th[i] < -32768 ? -32768 : sh[i] + th[i]);
  LOOP(rh, sh[i] < 0 ? -sh[i] : sh[i]); LOOP(wh, (unsigned short)((uh[i] >> 8) | (uh[i] << 8)));
}
__attribute__((noinline)) void words(void) {
  LOOP(ri, si[i] + ti[i]); LOOP(ri, si[i] - ti[i]); LOOP(wi, ui[i] * vi[i]);
  LOOP(ri, si[i] < ti[i] ? si[i] : ti[i]); LOOP(ri, si[i] > ti[i] ? si[i] : ti[i]);
  LOOP(wi, ui[i] < vi[i] ? ui[i] : vi[i]); LOOP(wi, ui[i] > vi[i] ? ui[i] : vi[i]);
  LOOP(ri, si[i] >> 7); LOOP(wi, ui[i] >> 7); LOOP(wi, ui[i] << 9); LOOP(wi, (ui[i] << 13) | (ui[i] >> 19));
  LOOP(ri, si[i] < 0 ? -si[i] : si[i]); LOOP(wi, __builtin_bswap32(ui[i])); LOOP(wi, __builtin_popcount(ui[i]));
  LOOP(wi, ui[i] << (vi[i] & 15)); LOOP(wi, ui[i] >> (vi[i] & 15));
  LOOP(rl, sl[i] + tl[i]); LOOP(rl, sl[i] - tl[i]); LOOP(rl, sl[i] > tl[i] ? sl[i] : tl[i]); LOOP(rl, sl[i] >> 9);
  for (int i = 0; i < N; i++) rl[i] = (long long)si[i] * ti[i]; SUM(rl);
  for (int i = 0; i < N; i++) rl[i] = (unsigned long long)ui[i] * vi[i]; SUM(rl);
}
__attribute__((noinline)) void reduce(void) {
  long long a = 0; int b = 0; unsigned c = 0, d = 0, e = 0; int mx = -1000000000, mn = 1000000000; unsigned x = 0;
  for (int i = 0; i < N; i++) a += si[i];
  for (int i = 0; i < N; i++) b += sh[i] * th[i];
  for (int i = 0; i < N; i++) c += ub[i];
  for (int i = 0; i < N; i++) d += ub[i] > vb[i] ? ub[i] - vb[i] : vb[i] - ub[i];
  for (int i = 0; i < N; i++) e += __builtin_popcount(ui[i]);
  for (int i = 0; i < N; i++) mx = si[i] > mx ? si[i] : mx;
  for (int i = 0; i < N; i++) mn = si[i] < mn ? si[i] : mn;
  for (int i = 0; i < N; i++) x ^= ui[i];
  printf("%lld %d %u %u %u %d %d %u\n", a, b, c, d, e, mx, mn, x);
}
__attribute__((noinline)) void shuffles(void) {
  LOOP(ri, si[N - 1 - i]); LOOP(rb, sb[N - 1 - i]); LOOP(rh, sh[N - 1 - i]);
  for (int i = 0; i < N / 2; i++) { ri[2 * i] = ti[i]; ri[2 * i + 1] = si[i]; } SUM(ri);
  for (int i = 0; i < N / 4; i++) { ri[i] = si[4 * i + 1] + ti[4 * i + 3]; } SUM(ri);
  LOOP(ri, ub[i]); LOOP(ri, sb[i]); LOOP(ri, sh[i]); LOOP(rb, (signed char)si[i]); LOOP(rh, (short)si[i]);
}
int main(void) { init(); bytes(); halves(); words(); reduce(); shuffles(); return 0; }
