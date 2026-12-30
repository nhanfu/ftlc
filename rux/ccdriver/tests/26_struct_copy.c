int printf(const char *fmt, ...);
struct Node { int k; long v; char pad[5]; };
struct Node gnode = {7, 9000000000L, "abcd"};
int main(void) {
  struct Node a = gnode;
  struct Node b;
  struct Node arr[3];
  b = a;
  b.k = 9;
  arr[0] = a;
  arr[1] = b;
  arr[2] = gnode;
  gnode.k += 1;
  printf("%d %ld %s|%d %ld|%d %d %ld\n", a.k, a.v, a.pad, b.k, b.v, arr[2].k, gnode.k, gnode.v);
  return (a.k + b.k + arr[1].k + (int)arr[2].v) & 127;
}
