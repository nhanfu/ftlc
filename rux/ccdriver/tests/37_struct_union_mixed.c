int printf(const char *fmt, ...);
union Num { int i; unsigned char b[4]; double d; };
struct Entry { char name; int kind; union Num value; };
struct Entry table[3] = {
  { 'a', 0, { .i = 0x01020304 } },
  { 'b', 1, { .d = 3.5 } },
  { 'c', 0, { .i = -7 } }
};
int main(void) {
  struct Entry *e = table;
  for (int k = 0; k < 3; k++) {
    printf("%c:%d:", e[k].name, e[k].kind);
    if (e[k].kind == 0) {
      printf("%d:%d ", e[k].value.i, e[k].value.b[0]);
    } else {
      printf("%.2f ", e[k].value.d);
    }
  }
  table[0].value.b[2] = 9;
  table[1].value.d += 1.25;
  printf("| %x %.2f\n", table[0].value.i, table[1].value.d);
  return (table[0].value.b[1] + (int)table[1].value.d) & 127;
}
