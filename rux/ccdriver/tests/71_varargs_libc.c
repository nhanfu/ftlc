#include <stdio.h>

int main(void) {
  int i = 17;
  long l = 5000000000L;
  double d = 3.25;
  char *s = "hello";

  fprintf(stdout, "%d %ld %.2f %s %d %d %d %d\n", i, l, d, s, 1, 2, 3, 4);
  const char *fmt = "%d %ld %.2f %s %d %d %d %d\n";
  fprintf(stdout, fmt, 7, 8L, 1.25, "dynamic", 9, 10, 11, 12);
  fprintf(stdout, "plain-fprintf\n");

  char b[160];
  int n = sprintf(b, "%d|%ld|%.2f|%s|%d|%d|%d|%d", i, l, d, s, 10, 20, 30, 40);
  printf("sprintf(%d): %s\n", n, b);

  char c[160];
  int m = snprintf(c, sizeof c, "%s %d %ld %.1f %d %d %d %d", s, i, l, d, 5, 6, 7, 8);
  printf("snprintf(%d): %s\n", m, c);

  int a = 0;
  long lb = 0;
  double dd = 0.0;
  char word[32];
  int x1 = 0, x2 = 0, x3 = 0, x4 = 0;
  int k = sscanf("123 5000000000 2.5 world 9 8 7 6", "%d %ld %lf %s %d %d %d %d",
                 &a, &lb, &dd, word, &x1, &x2, &x3, &x4);
  printf("sscanf(%d): %d %ld %.2f %s %d %d %d %d\n", k, a, lb, dd, word, x1, x2, x3, x4);

  FILE *f = fopen("/tmp/rux_varargs_scan.tmp", "w");
  if (f != 0) {
    fprintf(f, "%d %ld %.2f %s %d %d %d %d\n", 42, 5000000000L, 4.5, "file", 11, 12, 13, 14);
    fclose(f);
    f = fopen("/tmp/rux_varargs_scan.tmp", "r");
    int fa = 0;
    long fb = 0;
    double fd = 0.0;
    char fw[32];
    int f1 = 0, f2 = 0, f3 = 0, f4 = 0;
    int fr = fscanf(f, "%d %ld %lf %s %d %d %d %d", &fa, &fb, &fd, fw, &f1, &f2, &f3, &f4);
    fclose(f);
    printf("fscanf(%d): %d %ld %.2f %s %d %d %d %d\n", fr, fa, fb, fd, fw, f1, f2, f3, f4);

    f = fopen("/tmp/rux_varargs_scan.tmp", "w");
    fprintf(f, "77 88\n");
    fclose(f);
    if (freopen("/tmp/rux_varargs_scan.tmp", "r", stdin) != 0) {
      int sa = 0, sb = 0;
      int sr = scanf("%d %d", &sa, &sb);
      printf("scanf(%d): %d %d\n", sr, sa, sb);
    }
    remove("/tmp/rux_varargs_scan.tmp");
  }
  return 0;
}
