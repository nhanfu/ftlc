int printf(const char *fmt, ...);
struct Link { int value; int next; double weight; };
struct Link links[5] = {
  { 10, 2, 1.0 },
  { 20, -1, 2.0 },
  { 30, 4, 0.5 },
  { 40, 1, 3.0 },
  { 50, -1, 1.5 }
};
int main(void) {
  int head = 0;
  int sum = 0;
  double wsum = 0.0;
  struct Link *p = links;
  int i = head;
  while (i >= 0) {
    p[i].value += i * 2;
    sum += p[i].value;
    wsum += p[i].weight * (double)p[i].value;
    printf("%d:%d:%.1f ", i, p[i].value, p[i].weight);
    i = p[i].next;
  }
  printf("| %d %.1f\n", sum, wsum);
  return (sum + (int)wsum) & 127;
}
