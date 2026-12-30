int g4(int n, int a) {
  int s = 0, t = 1;
  if (a > 4) goto L;
  s = a * 3;
L:
  t = t * 3 + s; t = t ^ (t >> 2); t = t + (t << 1); t = t - s * 7;
  s = s * 5 + (t & 255); s = s ^ (s >> 3); s = s + (s << 2);
  t = t * 9 - s; t = t ^ (t >> 4); s = s + (t & 127) * 3;
  t = t + s; s = s - (t >> 2); t = t ^ (s * 5); s = s * 3 + t;
  if (s < n) goto L;
  return s + t;
}
int main(int argc, char **argv) { return g4(argc * 300, argc); }
