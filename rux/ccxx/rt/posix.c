/* What the headers of the Rux C++ path need from C: the functions that share a name with a struct, which the front
   end cannot tell apart, so the headers reach them through a macro; and <charconv>. */
#define _GNU_SOURCE
#include <errno.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

int __cxxrt_stat(const char *path, void *out) { return stat(path, out); }
int __cxxrt_lstat(const char *path, void *out) { return lstat(path, out); }
int __cxxrt_sigaction(int sig, int set, void (*handler)(int), const sigset_t *mask, int flags, void *old) {
  struct sigaction a;
  memset(&a, 0, sizeof a);
  a.sa_handler = handler;
  if (mask) a.sa_mask = *mask;
  a.sa_flags = flags;
  return sigaction(sig, set ? &a : 0, old);
}

static int digit(int c, int base) {
  int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'z' ? c - 'a' + 10 : c >= 'A' && c <= 'Z' ? c - 'A' + 10 : 36;
  return d < base ? d : -1;
}

/* std::from_chars: no white space, no '+', no prefix; *out is left alone unless it succeeds */
int __cxxrt_from_chars_long(const char *first, const char *last, int base, int is_signed, unsigned long max, long *out,
                            const char **end) {
  const char *p = first;
  unsigned long v = 0, limit;
  int negative = 0, over = 0, any = 0, d;
  if (is_signed && p < last && *p == '-') negative = 1, p++;
  limit = negative ? max + 1 : max;
  for (; p < last && (d = digit((unsigned char)*p, base)) >= 0; p++) {
    any = 1;
    if (v > (limit - (unsigned long)d) / (unsigned long)base) over = 1;
    else v = v * (unsigned long)base + (unsigned long)d;
  }
  if (!any) {
    *end = first;
    return EINVAL;
  }
  *end = p;
  if (over) return ERANGE;
  *out = (long)(negative ? 0ul - v : v);
  return 0;
}

int __cxxrt_from_chars_double(const char *first, const char *last, double *out, const char **end) {
  char buf[128], *stop;
  long n = last - first < (long)sizeof buf - 1 ? last - first : (long)sizeof buf - 1;
  double v;
  *end = first;
  /* strtod takes more than from_chars does: white space, a '+' and hexadecimal */
  if (n <= 0 || *first == '+' || *first == ' ' || (*first >= '\t' && *first <= '\r')) return EINVAL;
  memcpy(buf, first, (size_t)n);
  buf[n] = 0;
  for (char *x = buf; *x; x++)
    if (*x == 'x' || *x == 'X') *x = 0;
  errno = 0;
  v = strtod(buf, &stop);
  if (stop == buf) return EINVAL;
  *end = first + (stop - buf);
  if (errno == ERANGE) return ERANGE;
  *out = v;
  return 0;
}

int __cxxrt_to_chars_long(char *first, char *last, unsigned long v, int negative, int base, char **end) {
  char buf[72];
  int n = 0;
  do {
    buf[n++] = "0123456789abcdefghijklmnopqrstuvwxyz"[v % (unsigned long)base];
    v /= (unsigned long)base;
  } while (v);
  if (negative) buf[n++] = '-';
  if (last - first < n) {
    *end = last;
    return EOVERFLOW;
  }
  while (n) *first++ = buf[--n];
  *end = first;
  return 0;
}
