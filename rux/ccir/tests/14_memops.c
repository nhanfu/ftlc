struct Big { long a[8]; };
void copy(struct Big *d, const struct Big *s) { __builtin_memcpy(d, s, sizeof(*d)); }
void fill(char *p, int n) { __builtin_memset(p, 0x5a, n); }
int main(void) {
  struct Big a = {{1,2,3,4,5,6,7,8}}, b;
  char buf[16];
  copy(&b, &a);
  fill(buf, 9);
  return (int)b.a[3] + buf[2];
}
