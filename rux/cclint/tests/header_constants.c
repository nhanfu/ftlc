#include <stdio.h>
#include <dlfcn.h>
#include <time.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>
#include <unistd.h>
#include <sys/mman.h>
static unsigned long long n;
int main(int argc, char **argv) {
  (void)argv;
  void *h = argc == 2 ? dlopen("x", RTLD_NOW | RTLD_LOCAL) : NULL;
  struct timespec s;
  clock_gettime(CLOCK_MONOTONIC, &s);
  __asm__ volatile("" ::: "memory");
  printf("%s %s %s %s\n", h, s.tv_sec, s.tv_nsec, n);
  printf("%s %s %s %s %s %s\n", SIGINT, ENOENT, EINVAL, O_APPEND, STDERR_FILENO, errno);
  printf("%s %s %s %s\n", O_EXCL, O_NONBLOCK, SIGTERM, ERANGE);
  return 0;
}
