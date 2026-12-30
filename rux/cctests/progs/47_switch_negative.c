#include <stdio.h>
static const char *cls(long v) {
  switch (v) {
    case -1000000L: return "big-neg";
    case -1: return "minus-one";
    case 0: return "zero";
    case 0x7fffffffL: return "int-max";
    case 4294967296L: return "above-32";
    default: return "other";
  }
}
int main(void) {
  long xs[] = {-1000000L, -1, 0, 0x7fffffffL, 4294967296L, 77L};
  int i;
  for (i = 0; i < 6; i++) printf("%s\n", cls(xs[i]));
  return 0;
}
