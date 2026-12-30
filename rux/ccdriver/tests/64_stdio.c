#include <stdio.h>
int main(void) {
  printf("stdio %d %s %.2f\n", 42, "ok", 3.5);
  puts("puts-line");
  putchar('C');
  putchar('\n');
  printf("ret=%d\n", printf("abc"));
  if (stdin == 0 || stdout == 0 || stderr == 0) return 91;
  fputs("fputs-out\n", stdout);
  fputc('D', stdout);
  fputc('\n', stdout);
  fputs("fputs-err\n", stderr);
  fprintf(stdout, "plain-fprintf\n");
  fflush(stdout);
  fflush(stderr);
  char buf[16];
  FILE *f = fopen("/dev/null", "w");
  if (f == 0) return 92;
  fputs("discard\n", f);
  fclose(f);
  return (int)sizeof(buf) + (stdout != stderr);
}
