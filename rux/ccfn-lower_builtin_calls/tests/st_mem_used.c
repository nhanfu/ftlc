#include <string.h>
char *cp(char *d, char *s) { return memcpy(d, s, 12); }
char *ms(char *d, int c) { return memset(d, c, 6); }
char *mv(char *d, char *s) { return memmove(d, s, 5); }
int use(char *d, char *s) {
  char *r = cp(d, s);
  char *t = ms(d, 9);
  return r[0] + t[1] + mv(d, s)[2];
}
int main(void) { char a[32], b[32]; return use(a, b); }
