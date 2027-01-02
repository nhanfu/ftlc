static const long table[8] = {2, 3, 5, 7, 11, 13, 17, 19};
long find(const long *a, long n, long which) {
  long want = table[which & 7];
  for (long i = 0; i < n; i++) {
    if (a[i] == want)
      return i * want;
  }
  return -1;
}
int main(void) { long a[4] = {4, 7, 11, 2}; return (int)find(a, 4, 3); }
