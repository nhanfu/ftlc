#include <stdio.h>
#define SQUARE(x) ((x) * (x))
#define ADD1(x) ((x) + 1)
#define APPLY(f, x) f(f(x))
#define OBJ 3
#define TWICE OBJ + OBJ
#define FUNC_LIKE(x) (OBJ * (x))
#define NOT_CALLED FUNC_LIKE
int main(void) {
  printf("%d\n", APPLY(SQUARE, 3));
  printf("%d\n", APPLY(ADD1, 10));
  printf("%d\n", TWICE * 2);
  printf("%d\n", NOT_CALLED(4));
  printf("%d\n", SQUARE(OBJ + 1));
#if defined(OBJ) && OBJ > 2 && !defined(MISSING)
  printf("cond ok\n");
#elif 1
  printf("wrong\n");
#else
  printf("wrong\n");
#endif
  return 0;
}
