// a used or alias attribute keeps every static function of the unit
#include <stdio.h>
static int __attribute__((used)) kept(void) { return 1; }
int main(void) { puts("ok"); return 0; }
