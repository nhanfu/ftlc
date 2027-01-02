/* wasmrt.c: output runtime for Rux-lowered C programs under ccwasm.
   It is compiled in the same translation unit as the user program.  The
   printf family formats into a sink writing through the WASI fd_write
   import; the remaining libc calls are host imports supplied by the test
   harness (or, for __ftl_exit, call the WASI proc_exit import). */
#include <stdarg.h>
#include <stdio.h>

int __wasi_fd_write(int fd, int iovs, int n, int nw);
int __wasi_args_sizes_get(int argc, int size);
int __wasi_args_get(int argv, int buf);
int __wasi_environ_sizes_get(int count, int size);
int __wasi_environ_get(int env, int buf);
void __wasi_proc_exit(int code);

int __ftl_argc;
char **__ftl_argv;
char **environ;
static char __rux_argbuf[4096];
static unsigned int __rux_argptrs[64];
static char *__rux_argv_store[65];
static char *__rux_env_store[1];

void __ftl_wasi_init(void) {
  int argc = 0;
  int argsz = 0;
  int envc = 0;
  int envsz = 0;
  __rux_argv_store[0] = 0;
  __rux_env_store[0] = 0;
  __ftl_argc = 0;
  __ftl_argv = __rux_argv_store;
  environ = __rux_env_store;
  if (__wasi_args_sizes_get((int)(unsigned long)&argc, (int)(unsigned long)&argsz) == 0
      && argc >= 0 && argc < 64 && argsz > 0 && argsz <= 4096) {
    if (__wasi_args_get((int)(unsigned long)__rux_argptrs,
                        (int)(unsigned long)__rux_argbuf) == 0) {
      int i = 0;
      while (i < argc) {
        __rux_argv_store[i] = (char *)(unsigned long)__rux_argptrs[i];
        i = i + 1;
      }
      __rux_argv_store[argc] = 0;
      __ftl_argc = argc;
    }
  }
  if (__wasi_environ_sizes_get((int)(unsigned long)&envc, (int)(unsigned long)&envsz) != 0) {
    envc = 0;
  }
}

struct __rux_iovec { unsigned int buf; unsigned int len; };
struct __rux_sink { char *buf; unsigned long cap; unsigned long pos; int fd; };

static void __rux_write_fd(int fd, const char *p, unsigned long n) {
  while (n > 0) {
    unsigned long chunk = n;
    if (chunk > 65536) chunk = 65536;
    struct __rux_iovec v;
    v.buf = (unsigned int)(unsigned long)p;
    v.len = (unsigned int)chunk;
    unsigned int done = 0;
    int e = __wasi_fd_write(fd, (int)(unsigned long)&v, 1, (int)(unsigned long)&done);
    if (e != 0 || done == 0) return;
    p += done;
    n -= done;
  }
}

static void __rux_sput(struct __rux_sink *s, const char *p, unsigned long n) {
  if (s->buf != 0) {
    unsigned long room = s->cap > 0 ? s->cap - 1 : 0;
    unsigned long at = s->pos < room ? s->pos : room;
    unsigned long take = room - at;
    if (take > n) take = n;
    unsigned long i = 0;
    while (i < take) {
      s->buf[at + i] = p[i];
      i = i + 1;
    }
    s->pos = s->pos + n;
  } else {
    __rux_write_fd(s->fd, p, n);
    s->pos = s->pos + n;
  }
}

static void __rux_sputc(struct __rux_sink *s, int c) {
  char b;
  b = (char)c;
  __rux_sput(s, &b, 1);
}

static void __rux_spaces(struct __rux_sink *s, int n, int c) {
  char b;
  b = (char)c;
  while (n > 0) {
    __rux_sput(s, &b, 1);
    n = n - 1;
  }
}

static long __rux_va_long(char **ap) {
  char *p = *ap;
  long v = *(long *)p;
  *ap = p + 8;
  return v;
}

static double __rux_va_double(char **ap) {
  char *p = *ap;
  double v = *(double *)p;
  *ap = p + 8;
  return v;
}

static void *__rux_va_ptr(char **ap) {
  char *p = *ap;
  void *v = *(void **)p;
  *ap = p + 8;
  return v;
}

static int __rux_isdigit(int c) {
  return c >= 48 && c <= 57;
}

static unsigned long __rux_udec(unsigned long v, char *out) {
  char tmp[32];
  int n = 0;
  if (v == 0) {
    tmp[n] = '0';
    n = 1;
  } else {
    while (v > 0) {
      unsigned long d = v % 10;
      tmp[n] = (char)(48 + d);
      n = n + 1;
      v = v / 10;
    }
  }
  int i = 0;
  while (i < n) {
    out[i] = tmp[n - 1 - i];
    i = i + 1;
  }
  return (unsigned long)n;
}

static void __rux_fmt_int(struct __rux_sink *s, unsigned long u, int neg, int base,
                          int upper, int flags, int width, int prec) {
  char dig[96];
  int nd = 0;
  int orig_zero = u == 0 ? 1 : 0;
  if (u == 0) {
    if (prec == 0) {
      nd = 0;
    } else {
      dig[0] = '0';
      nd = 1;
    }
  } else {
    while (u > 0) {
      unsigned long d = u % (unsigned long)base;
      if (d < 10) dig[nd] = (char)(48 + d);
      else if (upper == 1) dig[nd] = (char)(55 + d);
      else dig[nd] = (char)(87 + d);
      nd = nd + 1;
      u = u / (unsigned long)base;
    }
  }
  char rev[96];
  int i = 0;
  while (i < nd) {
    rev[i] = dig[nd - 1 - i];
    i = i + 1;
  }
  char pre[4];
  int np = 0;
  if (neg == 1) {
    pre[np] = '-';
    np = np + 1;
  } else if ((flags & 4) != 0) {
    pre[np] = '+';
    np = np + 1;
  } else if ((flags & 8) != 0) {
    pre[np] = ' ';
    np = np + 1;
  }
  if ((flags & 16) != 0) {
    if (base == 16 && orig_zero == 0 && (nd > 0 || prec != 0)) {
      pre[np] = '0';
      pre[np + 1] = upper == 1 ? 'X' : 'x';
      np = np + 2;
    }
  }
  int zeros = 0;
  if (prec > nd) zeros = prec - nd;
  if ((flags & 16) != 0 && base == 8) {
    if (nd == 0) {
      rev[0] = '0';
      nd = 1;
      zeros = 0;
    } else if (rev[0] != '0' && prec <= nd) {
      zeros = 1;
    }
  }
  int total = np + zeros + nd;
  int pad = width > total ? width - total : 0;
  int left = (flags & 1) != 0;
  if ((flags & 2) != 0 && left == 0 && prec < 0) {
    zeros = zeros + pad;
    pad = 0;
  }
  if (left == 0) __rux_spaces(s, pad, ' ');
  int k = 0;
  while (k < np) { __rux_sputc(s, pre[k]); k = k + 1; }
  __rux_spaces(s, zeros, '0');
  i = 0;
  while (i < nd) { __rux_sputc(s, rev[i]); i = i + 1; }
  if (left == 1) __rux_spaces(s, pad, ' ');
}

static int __rux_digits(double v, char *digits, int *dexp) {
  unsigned long bits = *(unsigned long *)&v;
  int expo = (int)((bits >> 52) & 2047);
  unsigned long frac = bits & 4503599627370495UL;
  unsigned long m;
  int k;
  if (expo == 0) {
    m = frac;
    k = 1074;
  } else {
    m = frac | 4503599627370496UL;
    k = 1075 - expo;
  }
  if (m == 0) {
    digits[0] = '0';
    digits[1] = 0;
    *dexp = 0;
    return 1;
  }
  unsigned long limbs[128];
  int i = 0;
  while (i < 128) {
    limbs[i] = 0;
    i = i + 1;
  }
  limbs[0] = m % 1000000000UL;
  limbs[1] = m / 1000000000UL;
  int nl = 2;
  if (limbs[1] == 0) {
    nl = 1;
  }
  if (k >= 0) {
    int t = 0;
    while (t < k) {
      unsigned long carry = 0;
      i = 0;
      while (i < nl) {
        unsigned long x = limbs[i] * 5UL + carry;
        limbs[i] = x % 1000000000UL;
        carry = x / 1000000000UL;
        i = i + 1;
      }
      if (carry != 0 && nl < 128) {
        limbs[nl] = carry;
        nl = nl + 1;
      }
      t = t + 1;
    }
  } else {
    int t = k;
    while (t < 0) {
      unsigned long carry = 0;
      i = 0;
      while (i < nl) {
        unsigned long x = limbs[i] * 2UL + carry;
        limbs[i] = x % 1000000000UL;
        carry = x / 1000000000UL;
        i = i + 1;
      }
      if (carry != 0 && nl < 128) {
        limbs[nl] = carry;
        nl = nl + 1;
      }
      t = t + 1;
    }
  }
  int nd = 0;
  unsigned long top = limbs[nl - 1];
  char tmp[16];
  int tn = 0;
  while (top > 0) {
    tmp[tn] = (char)(48 + top % 10);
    tn = tn + 1;
    top = top / 10;
  }
  while (tn > 0) {
    tn = tn - 1;
    digits[nd] = tmp[tn];
    nd = nd + 1;
  }
  int li = nl - 2;
  while (li >= 0) {
    unsigned long x = limbs[li];
    unsigned long q = 100000000UL;
    while (q > 0) {
      digits[nd] = (char)(48 + (x / q) % 10);
      nd = nd + 1;
      q = q / 10;
    }
    li = li - 1;
  }
  digits[nd] = 0;
  *dexp = nd - 1;
  if (k > 0) {
    *dexp = *dexp - k;
  }
  while (nd > 1 && digits[nd - 1] == '0') {
    nd = nd - 1;
  }
  digits[nd] = 0;
  return nd;
}

static int __rux_round_digits(const char *src, int nd, int keep, char *out, int *dexp) {
  int i = 0;
  if (nd <= keep) {
    while (i < nd) {
      out[i] = src[i];
      i = i + 1;
    }
    while (i < keep) {
      out[i] = '0';
      i = i + 1;
    }
    out[keep] = 0;
    return keep;
  }
  while (i < keep) {
    out[i] = src[i];
    i = i + 1;
  }
  int up = 0;
  char d = src[keep];
  if (d > '5') {
    up = 1;
  } else if (d == '5') {
    int j = keep + 1;
    while (j < nd && src[j] == '0') j = j + 1;
    if (j < nd) {
      up = 1;
    } else if (((out[keep - 1] - 48) & 1) == 1) {
      up = 1;
    }
  }
  if (up == 1) {
    i = keep - 1;
    while (i >= 0 && out[i] == '9') {
      out[i] = '0';
      i = i - 1;
    }
    if (i >= 0) {
      out[i] = (char)(out[i] + 1);
    } else {
      out[0] = '1';
      int j = 1;
      while (j < keep) {
        out[j] = '0';
        j = j + 1;
      }
      *dexp = *dexp + 1;
    }
  }
  out[keep] = 0;
  return keep;
}

static void __rux_double_pad(struct __rux_sink *s, const char *out, int o,
                             int flags, int width) {
  int pad = width > o ? width - o : 0;
  int left = (flags & 1) != 0;
  int signlen = 0;
  if (o > 0 && (out[0] == '-' || out[0] == '+' || out[0] == ' ')) signlen = 1;
  if ((flags & 2) != 0 && left == 0) {
    int k = 0;
    while (k < signlen) {
      __rux_sputc(s, out[k]);
      k = k + 1;
    }
    __rux_spaces(s, pad, '0');
    while (k < o) {
      __rux_sputc(s, out[k]);
      k = k + 1;
    }
    return;
  }
  if (left == 0) __rux_spaces(s, pad, ' ');
  __rux_sput(s, out, (unsigned long)o);
  if (left == 1) __rux_spaces(s, pad, ' ');
}

static void __rux_fmt_float_f(struct __rux_sink *s, double v, int prec, int flags,
                              int width, int upper) {
  char out[512];
  int o = 0;
  int neg = 0;
  unsigned long bits = *(unsigned long *)&v;
  unsigned long sign = bits >> 63;
  unsigned long expo = (bits >> 52) & 2047;
  if (sign == 1) neg = 1;
  if (expo == 2047) {
    const char *w;
    if ((bits & 4503599627370495UL) != 0) w = upper == 1 ? "NAN" : "nan";
    else w = upper == 1 ? "INF" : "inf";
    if (neg == 1) { out[o] = '-'; o = o + 1; }
    else if ((flags & 4) != 0) { out[o] = '+'; o = o + 1; }
    else if ((flags & 8) != 0) { out[o] = ' '; o = o + 1; }
    int k = 0;
    while (k < 3) { out[o] = w[k]; o = o + 1; k = k + 1; }
    __rux_double_pad(s, out, o, flags, width);
    return;
  }
  if (prec < 0) prec = 6;
  if (prec > 18) prec = 18;
  if (neg == 1) { out[o] = '-'; o = o + 1; }
  else if ((flags & 4) != 0) { out[o] = '+'; o = o + 1; }
  else if ((flags & 8) != 0) { out[o] = ' '; o = o + 1; }
  if (v < 0) v = -v;
  if ((bits & 9223372036854775807UL) == 0) {
    out[o] = '0';
    o = o + 1;
    if (prec > 0) {
      out[o] = '.';
      o = o + 1;
      int j = 0;
      while (j < prec) { out[o] = '0'; o = o + 1; j = j + 1; }
    }
    __rux_double_pad(s, out, o, flags, width);
    return;
  }
  char src[900];
  int dexp = 0;
  int nd = __rux_digits(v, src, &dexp);
  int keep = prec + dexp + 1;
  char rd[64];
  int lead = 0;
  if (keep <= 0) {
    int up = 0;
    if (keep == 0 && src[0] > '5') up = 1;
    else if (keep == 0 && src[0] == '5' && nd > 1) up = 1;
    if (up == 0) {
      out[o] = '0';
      o = o + 1;
      if (prec > 0) {
        out[o] = '.';
        o = o + 1;
        int j = 0;
        while (j < prec) { out[o] = '0'; o = o + 1; j = j + 1; }
      }
      __rux_double_pad(s, out, o, flags, width);
      return;
    }
    rd[0] = '1';
    rd[1] = 0;
    keep = 1;
    dexp = 0 - prec;
  } else {
    __rux_round_digits(src, nd, keep, rd, &dexp);
  }
  if (dexp >= 0) {
    int idig = dexp + 1;
    int j = 0;
    while (j < idig) {
      if (j < keep) out[o] = rd[j];
      else out[o] = '0';
      o = o + 1;
      j = j + 1;
    }
    if (prec > 0) {
      out[o] = '.';
      o = o + 1;
      j = 0;
      while (j < prec) {
        int idx = idig + j;
        if (idx < keep) out[o] = rd[idx];
        else out[o] = '0';
        o = o + 1;
        j = j + 1;
      }
    }
  } else {
    out[o] = '0';
    o = o + 1;
    lead = 0 - dexp - 1;
    if (prec > 0) {
      out[o] = '.';
      o = o + 1;
      int j = 0;
      while (j < lead) { out[o] = '0'; o = o + 1; j = j + 1; }
      j = 0;
      while (lead + j < prec) {
        if (j < keep) out[o] = rd[j];
        else out[o] = '0';
        o = o + 1;
        j = j + 1;
      }
    }
  }
  __rux_double_pad(s, out, o, flags, width);
}

static void __rux_fmt_float_e(struct __rux_sink *s, double v, int prec, int flags,
                              int width, int upper) {
  unsigned long bits = *(unsigned long *)&v;
  unsigned long expo = (bits >> 52) & 2047;
  if (expo == 2047) {
    __rux_fmt_float_f(s, v, prec, flags, width, upper);
    return;
  }
  if (prec < 0) prec = 6;
  if (prec > 18) prec = 18;
  int neg = 0;
  if ((bits >> 63) == 1) neg = 1;
  if (v < 0) v = -v;
  char src[900];
  int dexp = 0;
  int nd = __rux_digits(v, src, &dexp);
  char rd[64];
  int keep = prec + 1;
  __rux_round_digits(src, nd, keep, rd, &dexp);
  char out[300];
  int o = 0;
  if (neg == 1) { out[o] = '-'; o = o + 1; }
  else if ((flags & 4) != 0) { out[o] = '+'; o = o + 1; }
  else if ((flags & 8) != 0) { out[o] = ' '; o = o + 1; }
  out[o] = rd[0];
  o = o + 1;
  if (prec > 0) {
    out[o] = '.';
    o = o + 1;
    int j = 1;
    while (j < keep) { out[o] = rd[j]; o = o + 1; j = j + 1; }
  }
  out[o] = upper == 1 ? 'E' : 'e';
  o = o + 1;
  int e = dexp;
  if (e < 0) { out[o] = '-'; o = o + 1; e = -e; }
  else { out[o] = '+'; o = o + 1; }
  if (e >= 100) {
    char eb[8];
    unsigned long el = __rux_udec((unsigned long)e, eb);
    unsigned long j = 0;
    while (j < el) { out[o] = eb[j]; o = o + 1; j = j + 1; }
  } else if (e < 10) {
    out[o] = '0';
    out[o + 1] = (char)(48 + e);
    o = o + 2;
  } else {
    out[o] = (char)(48 + e / 10);
    out[o + 1] = (char)(48 + e % 10);
    o = o + 2;
  }
  __rux_double_pad(s, out, o, flags, width);
}

static void __rux_fmt_float_g(struct __rux_sink *s, double v, int prec, int flags,
                              int width, int upper) {
  if (prec < 0) prec = 6;
  if (prec == 0) prec = 1;
  double a = v < 0 ? -v : v;
  int e = 0;
  if (a != 0.0) {
    char ebuf[900];
    int ed = 0;
    __rux_digits(a, ebuf, &ed);
    e = ed;
  }
  char tmp[512];
  struct __rux_sink ts;
  ts.buf = tmp;
  ts.cap = 500;
  ts.pos = 0;
  ts.fd = 0;
  int fl = flags & ~(1 | 2);
  if (e < -4 || e >= prec) {
    int p2 = prec - 1;
    __rux_fmt_float_e(&ts, v, p2, fl, 0, upper);
  } else {
    int p2 = prec - 1 - e;
    if (p2 < 0) p2 = 0;
    __rux_fmt_float_f(&ts, v, p2, fl, 0, upper);
  }
  int len = (int)ts.pos;
  if (len > 500) len = 500;
  tmp[len] = 0;
  if ((flags & 16) == 0) {
    int exp_at = len;
    int i = 0;
    while (i < len) {
      if (tmp[i] == 'e' || tmp[i] == 'E') {
        exp_at = i;
        break;
      }
      i = i + 1;
    }
    int dot = -1;
    i = 0;
    while (i < exp_at) {
      if (tmp[i] == '.') {
        dot = i;
        break;
      }
      i = i + 1;
    }
    if (dot >= 0) {
      int end = exp_at;
      while (end > dot + 1 && tmp[end - 1] == '0') end = end - 1;
      if (end == dot + 1) end = dot;
      if (end < exp_at) {
        int j = end;
        while (exp_at < len) {
          tmp[j] = tmp[exp_at];
          j = j + 1;
          exp_at = exp_at + 1;
        }
        len = j;
        tmp[len] = 0;
      }
    }
  }
  int pad = width > len ? width - len : 0;
  int left = (flags & 1) != 0;
  int signlen = 0;
  if (len > 0 && (tmp[0] == '-' || tmp[0] == '+' || tmp[0] == ' ')) signlen = 1;
  if (left == 0) {
    if ((flags & 2) != 0) {
      int k = 0;
      while (k < signlen) { __rux_sputc(s, tmp[k]); k = k + 1; }
      __rux_spaces(s, pad, '0');
      while (k < len) { __rux_sputc(s, tmp[k]); k = k + 1; }
    } else {
      __rux_spaces(s, pad, ' ');
      __rux_sput(s, tmp, (unsigned long)len);
    }
  } else {
    __rux_sput(s, tmp, (unsigned long)len);
    __rux_spaces(s, pad, ' ');
  }
}

int __rux_vformat(struct __rux_sink *sk, const char *fmt, char **app) {
  char *ap = *app;
  int n = 0;
  while (fmt[n] != 0) {
    if (fmt[n] != '%') {
      __rux_sputc(sk, fmt[n]);
      n = n + 1;
      continue;
    }
    n = n + 1;
    if (fmt[n] == '%') {
      __rux_sputc(sk, '%');
      n = n + 1;
      continue;
    }
    int flags = 0;
    int more = 1;
    while (more == 1) {
      int c = fmt[n];
      if (c == '-') { flags = flags | 1; n = n + 1; }
      else if (c == '0') { flags = flags | 2; n = n + 1; }
      else if (c == '+') { flags = flags | 4; n = n + 1; }
      else if (c == ' ') { flags = flags | 8; n = n + 1; }
      else if (c == '#') { flags = flags | 16; n = n + 1; }
      else if (c == '\'') { n = n + 1; }
      else more = 0;
    }
    int width = 0;
    if (fmt[n] == '*') {
      width = (int)__rux_va_long(&ap);
      if (width < 0) { flags = flags | 1; width = -width; }
      n = n + 1;
    } else {
      while (__rux_isdigit(fmt[n]) == 1) {
        width = width * 10 + (fmt[n] - 48);
        n = n + 1;
      }
    }
    int prec = -1;
    if (fmt[n] == '.') {
      n = n + 1;
      prec = 0;
      if (fmt[n] == '*') {
        prec = (int)__rux_va_long(&ap);
        if (prec < 0) prec = -1;
        n = n + 1;
      } else {
        while (__rux_isdigit(fmt[n]) == 1) {
          prec = prec * 10 + (fmt[n] - 48);
          n = n + 1;
        }
      }
    }
    int len = 0;
    if (fmt[n] == 'h') {
      if (fmt[n + 1] == 'h') { len = 2; n = n + 2; }
      else { len = 1; n = n + 1; }
    } else if (fmt[n] == 'l') {
      if (fmt[n + 1] == 'l') { len = 3; n = n + 2; }
      else { len = 3; n = n + 1; }
    } else if (fmt[n] == 'z' || fmt[n] == 'j' || fmt[n] == 't' || fmt[n] == 'L') {
      len = 3; n = n + 1;
    }
    int c = fmt[n];
    n = n + 1;
    if (c == 0) break;
    if (c == 'd' || c == 'i') {
      long v = __rux_va_long(&ap);
      int neg = 0;
      unsigned long u;
      if (len == 0) v = (int)v;
      else if (len == 1) v = (short)v;
      else if (len == 2) v = (signed char)v;
      if (v < 0) {
        neg = 1;
        u = (unsigned long)(-(v + 1));
        u = u + 1;
      } else u = (unsigned long)v;
      __rux_fmt_int(sk, u, neg, 10, 0, flags, width, prec);
    } else if (c == 'u' || c == 'x' || c == 'X' || c == 'o') {
      unsigned long v = (unsigned long)__rux_va_long(&ap);
      int base = 10;
      if (c == 'x' || c == 'X') base = 16;
      else if (c == 'o') base = 8;
      if (len == 0) v = (unsigned int)v;
      else if (len == 1) v = (unsigned short)v;
      else if (len == 2) v = (unsigned char)v;
      int up = c == 'X' ? 1 : 0;
      __rux_fmt_int(sk, v, 0, base, up, flags, width, prec);
    } else if (c == 'c') {
      int v = (int)__rux_va_long(&ap);
      /* a wide character the C locale cannot write fails the whole call */
      if (len == 3 && (unsigned int)v > 127) return -1;
      int pad = width > 1 ? width - 1 : 0;
      if ((flags & 1) == 0) __rux_spaces(sk, pad, ' ');
      __rux_sputc(sk, v);
      if ((flags & 1) != 0) __rux_spaces(sk, pad, ' ');
    } else if (c == 's') {
      const char *p = (const char *)__rux_va_ptr(&ap);
      if (p == 0) p = "(null)";
      unsigned long l = 0;
      while (p[l] != 0) l = l + 1;
      if (prec >= 0 && (unsigned long)prec < l) l = (unsigned long)prec;
      int pad = width > (int)l ? width - (int)l : 0;
      if ((flags & 1) == 0) __rux_spaces(sk, pad, ' ');
      __rux_sput(sk, p, l);
      if ((flags & 1) != 0) __rux_spaces(sk, pad, ' ');
    } else if (c == 'p') {
      unsigned long v = (unsigned long)__rux_va_ptr(&ap);
      if (v == 0) {
        const char *p = "(nil)";
        int pad = width > 5 ? width - 5 : 0;
        if ((flags & 1) == 0) __rux_spaces(sk, pad, ' ');
        __rux_sput(sk, p, 5);
        if ((flags & 1) != 0) __rux_spaces(sk, pad, ' ');
      } else {
        __rux_fmt_int(sk, v, 0, 16, 0, flags | 16, width, prec);
      }
    } else if (c == 'f' || c == 'F') {
      double v = __rux_va_double(&ap);
      __rux_fmt_float_f(sk, v, prec, flags, width, c == 'F' ? 1 : 0);
    } else if (c == 'e' || c == 'E') {
      double v = __rux_va_double(&ap);
      __rux_fmt_float_e(sk, v, prec, flags, width, c == 'E' ? 1 : 0);
    } else if (c == 'g' || c == 'G') {
      double v = __rux_va_double(&ap);
      __rux_fmt_float_g(sk, v, prec, flags, width, c == 'G' ? 1 : 0);
    } else if (c == 'n') {
      void *p = __rux_va_ptr(&ap);
      if (p != 0) {
        if (len == 2) *(signed char *)p = (signed char)sk->pos;
        else if (len == 1) *(short *)p = (short)sk->pos;
        else if (len == 3) *(long *)p = (long)sk->pos;
        else *(int *)p = (int)sk->pos;
      }
    } else {
      __rux_sputc(sk, '%');
      __rux_sputc(sk, c);
    }
  }
  *app = ap;
  if (sk->buf != 0 && sk->cap > 0) {
    unsigned long room = sk->cap - 1;
    unsigned long at = sk->pos < room ? sk->pos : room;
    sk->buf[at] = 0;
  }
  return (int)sk->pos;
}

/* glibc writes nothing of a call that fails, so a format with %lc is tried on an empty buffer first */
static int __rux_emit(struct __rux_sink *sk, const char *fmt, char **app) {
  int i = 0;
  while (fmt[i] != 0) {
    if (fmt[i] == 'l' && fmt[i + 1] == 'c') {
      char none[1];
      struct __rux_sink dry;
      char *p = *app;
      dry.buf = none;
      dry.cap = 1;
      dry.pos = 0;
      dry.fd = 0;
      if (__rux_vformat(&dry, fmt, &p) < 0) return -1;
      break;
    }
    i = i + 1;
  }
  return __rux_vformat(sk, fmt, app);
}

int __rux_printf(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  char *p = ap;
  struct __rux_sink sk;
  sk.buf = 0;
  sk.cap = 0;
  sk.pos = 0;
  sk.fd = 1;
  return __rux_emit(&sk, fmt, &p);
}

int vprintf(const char *fmt, va_list ap) {
  char *p = ap;
  struct __rux_sink sk;
  sk.buf = 0;
  sk.cap = 0;
  sk.pos = 0;
  sk.fd = 1;
  return __rux_emit(&sk, fmt, &p);
}

int vfprintf(FILE *fp, const char *fmt, va_list ap) {
  char *p = ap;
  struct __rux_sink sk;
  sk.buf = 0;
  sk.cap = 0;
  sk.pos = 0;
  sk.fd = (int)(long)fp - 1;
  if (sk.fd == 3) return 0;
  return __rux_emit(&sk, fmt, &p);
}

int fprintf(FILE *fp, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  char *p = ap;
  struct __rux_sink sk;
  sk.buf = 0;
  sk.cap = 0;
  sk.pos = 0;
  sk.fd = (int)(long)fp - 1;
  if (sk.fd == 3) return 0;
  return __rux_emit(&sk, fmt, &p);
}

int vsnprintf(char *buf, unsigned long cap, const char *fmt, va_list ap) {
  char *p = ap;
  struct __rux_sink sk;
  sk.buf = buf;
  sk.cap = cap;
  sk.pos = 0;
  sk.fd = 0;
  return __rux_vformat(&sk, fmt, &p);
}

int vsprintf(char *buf, const char *fmt, va_list ap) {
  return vsnprintf(buf, 0x7fffffffUL, fmt, ap);
}

int snprintf(char *buf, unsigned long cap, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  char *p = ap;
  struct __rux_sink sk;
  sk.buf = buf;
  sk.cap = cap;
  sk.pos = 0;
  sk.fd = 0;
  return __rux_vformat(&sk, fmt, &p);
}

int sprintf(char *buf, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  char *p = ap;
  struct __rux_sink sk;
  sk.buf = buf;
  sk.cap = 0x7fffffffUL;
  sk.pos = 0;
  sk.fd = 0;
  return __rux_vformat(&sk, fmt, &p);
}

void qsort(void *base, unsigned long n, unsigned long sz, int (*cmp)(const void *, const void *)) {
  unsigned char *a = (unsigned char *)base;
  unsigned long i = 0;
  while (i < n) {
    unsigned long j = i;
    while (j > 0 && cmp(a + (j - 1) * sz, a + j * sz) > 0) {
      unsigned char *x = a + (j - 1) * sz;
      unsigned char *y = a + j * sz;
      unsigned long k = 0;
      while (k < sz) {
        unsigned char t = x[k];
        x[k] = y[k];
        y[k] = t;
        k = k + 1;
      }
      j = j - 1;
    }
    i = i + 1;
  }
}

void *bsearch(const void *key, const void *base, unsigned long n, unsigned long sz,
              int (*cmp)(const void *, const void *)) {
  const unsigned char *a = (const unsigned char *)base;
  unsigned long lo = 0;
  unsigned long hi = n;
  while (lo < hi) {
    unsigned long mid = (lo + hi) / 2;
    int c = cmp(key, a + mid * sz);
    if (c == 0) return (void *)(a + mid * sz);
    if (c < 0) hi = mid;
    else lo = mid + 1;
  }
  return 0;
}

FILE *stdin = (FILE *)1;
FILE *stdout = (FILE *)2;
FILE *stderr = (FILE *)3;

static void (*__rux_atexit_fns[32])(void);
static int __rux_atexit_n;

int __cxa_atexit(void (*fn)(void), void *arg, void *dso) {
  (void)arg;
  (void)dso;
  if (__rux_atexit_n >= 32) return -1;
  __rux_atexit_fns[__rux_atexit_n] = fn;
  __rux_atexit_n = __rux_atexit_n + 1;
  return 0;
}

int atexit(void (*fn)(void)) {
  return __cxa_atexit(fn, 0, 0);
}

void __ftl_exit(int code) {
  while (__rux_atexit_n > 0) {
    __rux_atexit_n = __rux_atexit_n - 1;
    __rux_atexit_fns[__rux_atexit_n]();
  }
  __wasi_proc_exit(code);
}

void exit(int code) {
  __ftl_exit(code);
}
