#include "common.h"

int counter = 5;
int table[4] = { 10, 20, 30, 40 };
const char *label = "multi";

static int secret = 7;
static int helper(int x) { return x + secret; }

int add_pair(const struct Pair *p) { return helper(p->a + p->b); }

int bump(int by) {
  static int calls = 1;
  calls += by * SCALE;
  counter += table[2];
  return calls + helper(0);
}
