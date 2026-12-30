int printf(const char *fmt, ...);
struct Bits { unsigned int a : 3; int b : 5; unsigned int c : 8; int d : 12; unsigned int e : 4; };
int gseed = 5;
int main(void) {
  struct Bits x;
  x.a = 5; x.b = -7; x.c = 200; x.d = -1000; x.e = 11;
  printf("%u %d %u %d %u\n", x.a, x.b, x.c, x.d, x.e);
  x.a += 4;
  x.b -= 3;
  x.d += 333;
  printf("%u %d %u %d %u\n", x.a, x.b, x.c, x.d, x.e);
  struct Bits arr[2];
  arr[0] = x;
  arr[1].a = gseed & 7;
  arr[1].b = -1;
  arr[1].c = 300;
  arr[1].d = 2047;
  arr[1].e = 15;
  printf("%u %d %u %d %u | %u %d\n", arr[0].a, arr[0].b, arr[0].c, arr[0].d, arr[0].e, arr[1].a, arr[1].b);
  return (int)(x.a + x.b + arr[1].b + arr[1].a);
}
