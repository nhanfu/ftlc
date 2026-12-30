unsigned char arr[8];
int f(unsigned char *p, int n) {
  int r = n;
  if (p[0] == 3) r = r + 4;
  if (p[0] == 3) return r * 5;
  return r;
}
int main(void) { return f(arr, 3); }
