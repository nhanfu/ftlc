// <malloc.h> for the Rux front end
#ifndef FTL_RUX_MALLOC_H
#define FTL_RUX_MALLOC_H
#include <cstdlib>
extern "C" {
void *memalign(size_t align, size_t n);
size_t malloc_usable_size(void *p);
int malloc_trim(size_t pad);
}
#endif
