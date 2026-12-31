struct S { unsigned char a, b, c, d; };
void f(struct S *s, unsigned x) {
  s->a = x; s->b = x >> 8; s->c = x >> 16; s->d = x >> 24;
}
int main(void) { struct S s; f(&s, 0x12345678u); return s.a + s.d; }
