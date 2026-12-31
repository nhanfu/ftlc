#include "inl.h"
int other(int x) { return sadd(x, 10) + madd(x, 2) + spow(x, 2); }
int use_static_counter(void) { return tucount() + shared_counter(); }
