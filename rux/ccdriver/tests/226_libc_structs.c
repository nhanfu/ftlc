#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <math.h>
int main(void) {
  div_t d = div(17, 5); ldiv_t l = ldiv(-100, 7); lldiv_t q = lldiv(1000000000000LL, 3);
  printf("%d %d %ld %ld %lld %lld\n", d.quot, d.rem, l.quot, l.rem, q.quot, q.rem);
  struct in_addr in; in.s_addr = htonl(0x7f000001); printf("%s\n", inet_ntoa(in));
  double ip; double fr = modf(3.75, &ip); int e; double m = frexp(48.0, &e);
  printf("%g %g %g %d %g\n", ip, fr, m, e, ldexp(1.5, 4));
  return 0;
}
