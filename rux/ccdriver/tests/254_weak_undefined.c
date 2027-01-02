#include <stdio.h>
/* a weak name nothing defines has the address 0 */
extern int nofn(void) __attribute__((weak));
extern int nov __attribute__((weak));
int (*tab[])(void) = { nofn };
int *ptrs[] = { &nov };
int main(void){
  int (*p)(void) = nofn; int *q = &nov;
  int n = 2;
  if (nofn) n = nofn();
  printf("%d %d %d %d\n", nofn != 0, &nov != 0, p != 0, q != 0);
  printf("%d %d %d\n", tab[0] != 0, ptrs[0] != 0, n);
  return 0; }
