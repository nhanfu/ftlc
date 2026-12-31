#include <stdio.h>
#include <string.h>

int main(void) {
  char buf[256];
  int n1 = -1, n2 = -1;
  unsigned int u = 305419896u;
  long long ll = -1234567890123LL;
  short sh = -1234;
  signed char sc = -42;
  unsigned short ush = 60000;
  double d = 12.3456;
  int r = snprintf(buf, sizeof buf, "a%n:%#x:%#o:%lld:%hd:%hhd:%hu:%*.*f:%n", &n1, u, 8, ll, sh, sc, ush, 10, 3, d, &n2);
  printf("%d %d %d [%s]\n", r, n1, n2, buf);
  char hex[] = "0x1f";
  int x = 0, consumed = 0;
  int k = sscanf(hex, "%x%n", &x, &consumed);
  printf("scan1 %d %d %d\n", k, x, consumed);
  char csv[] = "alpha, beta gamma";
  char a[16] = {0}, b[16] = {0}, c[16] = {0};
  int m = sscanf(csv, "%15[^,], %15s %15s", a, b, c);
  printf("scan2 %d [%s][%s][%s]\n", m, a, b, c);
  int oct = 0, dec = 0, neg = 0;
  int q = sscanf("077 -42 99", "%o %d %d", &oct, &neg, &dec);
  printf("scan3 %d %d %d %d\n", q, oct, neg, dec);
  char hi[8] = {0};
  int p = sscanf("hello world", "%3s", hi);
  printf("scan4 %d [%s]\n", p, hi);
  double f1 = 0, f2 = 0;
  int s = sscanf("1.5 2.25e2", "%lf %lf", &f1, &f2);
  printf("scan5 %d %.3f %.3f\n", s, f1, f2);
  return 0;
}
