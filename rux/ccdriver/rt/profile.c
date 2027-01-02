/* The runtime of -fprofile-generate, as FTLC's (rt/runtime/stdio_out.c, __ftl_prof_write): the counters of every unit
   that ran are added to the profile when the program exits, to the file FTLC_PROFILE names, or the one given at
   compile time, or EXECUTABLE.ftlprof. A profile that holds anything else is replaced. Counts of threads that run at
   once may be lost. */
int atexit(void (*fn)(void));
char *secure_getenv(const char *name);
unsigned long strlen(const char *s);
int strcmp(const char *a, const char *b);
int memcmp(const void *a, const void *b, unsigned long n);
void *memcpy(void *to, const void *from, unsigned long n);
void *malloc(unsigned long n);
long readlink(const char *path, char *buf, unsigned long n);
int open(const char *path, int flags, ...);
long read(int fd, void *buf, unsigned long n);
long write(int fd, const void *buf, unsigned long n);
int close(int fd);
int getpid(void);
int rename(const char *from, const char *to);
int unlink(const char *path);

#define UNITS 4096
static struct { unsigned long *counts; long n; const char *desc; } units[UNITS];
static int nunits;
static const char *given;

static void save(void) {
  static char path[4096], tmp[4096 + 32];
  const char *name = secure_getenv("FTLC_PROFILE");
  if (!name || !*name) name = given;
  if (!name || !*name) {
    long len = readlink("/proc/self/exe", path, sizeof path - 16);
    if (len <= 0) return;
    memcpy(path + len, ".ftlprof", 9);
    name = path;
  }
  long pl = (long)strlen(name);
  if (pl > 4096) return;
  /* the units in the order of their descriptions, so that runs that reach them in another order add up */
  for (int i = 1; i < nunits; i++)
    for (int j = i; j > 0 && strcmp(units[j - 1].desc, units[j].desc) > 0; j--) {
      unsigned long *c = units[j].counts;
      long n = units[j].n;
      const char *d = units[j].desc;
      units[j] = units[j - 1];
      units[j - 1].counts = c, units[j - 1].n = n, units[j - 1].desc = d;
    }
  long size = 0;
  for (int i = 0; i < nunits; i++) size += (long)strlen(units[i].desc) + 8 * units[i].n;
  char *now = malloc(size + 1), *old = malloc(size + 1);
  if (!now || !old) return;
  long got = 0, k = 0;
  int fd = open(name, 0);
  while (fd >= 0 && got <= size && (k = read(fd, old + got, size + 1 - got)) > 0) got += k;
  if (fd >= 0) close(fd);
  int same = got == size;
  long at = 0;
  for (int i = 0; same && i < nunits; i++) {
    long d = (long)strlen(units[i].desc);
    same = memcmp(old + at, units[i].desc, d) == 0;
    at += d + 8 * units[i].n;
  }
  at = 0;
  for (int i = 0; i < nunits; i++) {
    long d = (long)strlen(units[i].desc);
    memcpy(now + at, units[i].desc, d);
    at += d;
    for (long c = 0; c < units[i].n; c++, at += 8) {
      unsigned long v = 0;
      if (same) memcpy(&v, old + at, 8);
      v += units[i].counts[c];
      memcpy(now + at, &v, 8);
    }
  }
  memcpy(tmp, name, pl);
  memcpy(tmp + pl, ".tmp", 4);
  k = pl + 4;
  for (long v = getpid(); v; v /= 10) tmp[k++] = (char)('0' + v % 10);
  tmp[k] = 0;
  fd = open(tmp, 01101, 0644);
  if (fd < 0) return;
  for (got = 0; got < size && (k = write(fd, now + got, size - got)) > 0;) got += k;
  close(fd);
  if (got != size || rename(tmp, name) != 0) unlink(tmp);
}

/* called at the entry of every instrumented function; counts[n] tells whether the unit is known */
void __rux_prof_enter(unsigned long *counts, long n, const char *desc, const char *path) {
  if (counts[n]) return;
  counts[n] = 1;
  if (!nunits) {
    given = path;
    atexit(save);
  }
  if (nunits < UNITS) {
    units[nunits].counts = counts, units[nunits].n = n, units[nunits].desc = desc;
    nunits++;
  }
}
