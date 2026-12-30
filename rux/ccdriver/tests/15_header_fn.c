#include "helper.h"
int main(void) {
  int s = 0;
  for (int i = 0; i < 6; i++) s += helper(i);
  return s & 255;
}
