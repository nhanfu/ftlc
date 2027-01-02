// <sys/mman.h> for the Rux front end
#ifndef FTL_RUX_SYS_MMAN_H
#define FTL_RUX_SYS_MMAN_H
#include <cstddef>
#define PROT_NONE 0
#define PROT_READ 1
#define PROT_WRITE 2
#define PROT_EXEC 4
#define MAP_SHARED 1
#define MAP_PRIVATE 2
#define MAP_FIXED 16
#define MAP_ANONYMOUS 32
#define MAP_ANON 32
#define MAP_NORESERVE 0x4000
#define MAP_STACK 0x20000
#define MADV_NORMAL 0
#define MADV_SEQUENTIAL 2
#define MADV_WILLNEED 3
#define MADV_DONTNEED 4
#define MADV_HUGEPAGE 14
#define MAP_FAILED ((void *)-1)
extern "C" {
void *mmap(void *at, size_t n, int prot, int flags, int fd, long offset);
int munmap(void *at, size_t n);
int mprotect(void *at, size_t n, int prot);
int madvise(void *at, size_t n, int advice);
}
#endif
