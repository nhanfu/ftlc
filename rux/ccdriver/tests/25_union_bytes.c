int printf(const char *fmt, ...);
union U { int i; unsigned char b[4]; unsigned short s[2]; };
int gcount = 3;
int main(void) {
  union U u;
  u.i = 0x11223344;
  printf("%x %d %d %d %d\n", u.i, u.b[0], u.b[1], u.b[2], u.b[3]);
  u.b[0] = 0xaa;
  printf("%x %d %d\n", u.i, u.s[0], u.s[1]);
  union U arr[3];
  for (int i = 0; i < 3; i++) arr[i].i = i * 0x01010101 + gcount;
  printf("%x %x %x\n", arr[0].i, arr[1].i, arr[2].i);
  return (u.b[0] + arr[2].b[3]) & 255;
}
