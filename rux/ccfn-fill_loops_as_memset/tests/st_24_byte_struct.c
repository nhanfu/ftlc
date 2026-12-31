#include <string.h>
struct flag { char on; };
void *keep;
void clear_flags(struct flag *f, long n) {
  for (long i = 0; i < n; i++) f[i].on = 0;
}
int main(void) {
  struct flag fl[40];
  memset(fl, 1, sizeof fl);
  clear_flags(fl, 25);
  keep = fl;
  return fl[3].on;
}
