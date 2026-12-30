int printf(const char *fmt, ...);
struct Inner { short s; char c[4]; double d; };
struct Outer { int id; struct Inner in; int *ptr; int vals[3]; };
int gdata[4] = { 11, 22, 33, 44 };
struct Outer g = { 5, { -3, "abc", 2.5 }, gdata + 1, { 7, 8, 9 } };
int main(void) {
  struct Outer *po = &g;
  po->id += 2;
  po->in.s += 5;
  po->in.c[1] = 'Z';
  *po->ptr = 99;
  po->vals[2] += po->vals[0];
  printf("%d %d %s %.2f %d %d %d %d\n",
    po->id, po->in.s, po->in.c, po->in.d,
    gdata[1], gdata[2], po->vals[2], po->vals[1]);
  return (po->id + po->in.s + gdata[2] + po->vals[2]) & 127;
}
