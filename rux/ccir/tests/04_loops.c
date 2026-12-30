int sum(int n) {
  int s = 0;
  for (int i = 0; i < n; i++) s += i * i;
  return s;
}
int while_sum(int n) {
  int s = 0, i = 0;
  while (i < n) { s += i; i++; }
  return s;
}
int dowhile(int n) {
  int s = 1;
  do { s = s * 3 + n; n--; } while (n > 0);
  return s;
}
int nested(int n) {
  int s = 0;
  for (int i = 0; i < n; i++)
    for (int j = 0; j < i; j++) s += i - j;
  return s;
}
int main(void) { return sum(9) + while_sum(7) + dowhile(5) + nested(6); }
