#include "common.h"

static int secret = 20;
static int helper(int x) { return x - secret; }

int other_value(int x) {
  return helper(x) + table[1] + counter;
}
