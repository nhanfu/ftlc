long arr[8];
long f(long *p, long n) {
  long r = n;
  if (p[1] >= 6) r = r + p[0];
  if (p[1] >= 6) return r * 2;
  return r;
}
int main(void) { return (int)f(arr, 3); }
