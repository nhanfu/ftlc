int printf(const char *fmt, ...);
int putchar(int c);
int puts(const char *s);

typedef unsigned long size_t;

static size_t slen(const char *s) {
  const char *p = s;
  while (*p != '\0') {
    p++;
  }
  return (size_t)(p - s);
}

static int scmp(const char *a, const char *b) {
  while (*a != '\0' && *a == *b) {
    a++;
    b++;
  }
  return (unsigned char)*a - (unsigned char)*b;
}

static int sncmp(const char *a, const char *b, size_t n) {
  while (n > 0 && *a != '\0' && *a == *b) {
    a++;
    b++;
    n--;
  }
  if (n == 0) {
    return 0;
  }
  return (unsigned char)*a - (unsigned char)*b;
}

static char *scpy(char *dst, const char *src) {
  char *p = dst;
  while ((*p++ = *src++) != '\0') {
    ;
  }
  return dst;
}

static char *sncpy(char *dst, const char *src, size_t n) {
  size_t i = 0;
  while (i < n && src[i] != '\0') {
    dst[i] = src[i];
    i++;
  }
  while (i < n) {
    dst[i] = '\0';
    i++;
  }
  return dst;
}

static char *scat(char *dst, const char *src) {
  char *p = dst;
  while (*p != '\0') {
    p++;
  }
  while ((*p++ = *src++) != '\0') {
    ;
  }
  return dst;
}

static char *sncat(char *dst, const char *src, size_t n) {
  char *p = dst;
  while (*p != '\0') {
    p++;
  }
  while (n > 0 && *src != '\0') {
    *p++ = *src++;
    n--;
  }
  *p = '\0';
  return dst;
}

static const char *schr(const char *s, int c) {
  while (*s != '\0') {
    if (*s == (char)c) {
      return s;
    }
    s++;
  }
  return c == 0 ? s : (const char *)0;
}

static const char *srchr(const char *s, int c) {
  const char *last = (const char *)0;
  while (*s != '\0') {
    if (*s == (char)c) {
      last = s;
    }
    s++;
  }
  if (c == 0) {
    return s;
  }
  return last;
}

static const char *sstr(const char *hay, const char *needle) {
  size_t n = slen(needle);
  if (n == 0) {
    return hay;
  }
  while (*hay != '\0') {
    if (sncmp(hay, needle, n) == 0) {
      return hay;
    }
    hay++;
  }
  return (const char *)0;
}

static void *memcpy_(void *dst, const void *src, size_t n) {
  unsigned char *d = (unsigned char *)dst;
  const unsigned char *s = (const unsigned char *)src;
  while (n > 0) {
    *d++ = *s++;
    n--;
  }
  return dst;
}

static void *memset_(void *dst, int c, size_t n) {
  unsigned char *d = (unsigned char *)dst;
  while (n > 0) {
    *d++ = (unsigned char)c;
    n--;
  }
  return dst;
}

static void *memmove_(void *dst, const void *src, size_t n) {
  unsigned char *d = (unsigned char *)dst;
  const unsigned char *s = (const unsigned char *)src;
  if (d < s) {
    while (n > 0) {
      *d++ = *s++;
      n--;
    }
  } else if (d > s) {
    d += n;
    s += n;
    while (n > 0) {
      *--d = *--s;
      n--;
    }
  }
  return dst;
}

static int memcmp_(const void *a, const void *b, size_t n) {
  const unsigned char *x = (const unsigned char *)a;
  const unsigned char *y = (const unsigned char *)b;
  while (n > 0) {
    if (*x != *y) {
      return *x - *y;
    }
    x++;
    y++;
    n--;
  }
  return 0;
}

static void reverse(char *s) {
  size_t i = 0;
  size_t j = slen(s);
  if (j != 0) {
    j--;
    while (i < j) {
      char t = s[i];
      s[i] = s[j];
      s[j] = t;
      i++;
      j--;
    }
  }
}

static int is_space(char c) {
  return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

static int is_lower(char c) {
  return c >= 'a' && c <= 'z';
}

static int is_upper(char c) {
  return c >= 'A' && c <= 'Z';
}

static int is_digit(char c) {
  return c >= '0' && c <= '9';
}

static int is_alpha(char c) {
  return is_lower(c) || is_upper(c);
}

static int is_alnum(char c) {
  return is_alpha(c) || is_digit(c);
}

static char to_upper(char c) {
  if (is_lower(c)) {
    return (char)(c - 'a' + 'A');
  }
  return c;
}

static char to_lower(char c) {
  if (is_upper(c)) {
    return (char)(c - 'A' + 'a');
  }
  return c;
}

static void upper(char *s) {
  while (*s != '\0') {
    *s = to_upper(*s);
    s++;
  }
}

static void lower(char *s) {
  while (*s != '\0') {
    *s = to_lower(*s);
    s++;
  }
}

static char *trim_left(char *s) {
  while (*s != '\0' && is_space(*s)) {
    s++;
  }
  return s;
}

static char *trim_right(char *s) {
  size_t n = slen(s);
  while (n > 0 && is_space(s[n - 1])) {
    n--;
  }
  s[n] = '\0';
  return s;
}

static char *trim(char *s) {
  return trim_right(trim_left(s));
}

static int to_int(const char *s) {
  int sign = 1;
  int v = 0;
  while (is_space(*s)) {
    s++;
  }
  if (*s == '-') {
    sign = -1;
    s++;
  } else if (*s == '+') {
    s++;
  }
  while (is_digit(*s)) {
    v = v * 10 + (*s - '0');
    s++;
  }
  return v * sign;
}

static const char *skip_int(const char *s) {
  while (is_space(*s)) {
    s++;
  }
  if (*s == '+' || *s == '-') {
    s++;
  }
  while (is_digit(*s)) {
    s++;
  }
  return s;
}

static char *from_int(char *buf, int v) {
  char tmp[64];
  int n = 0;
  int neg = 0;
  unsigned int u;
  if (v == 0) {
    buf[0] = '0';
    buf[1] = '\0';
    return buf;
  }
  if (v < 0) {
    neg = 1;
    u = (unsigned int)(0 - (long)v);
  } else {
    u = (unsigned int)v;
  }
  while (u != 0) {
    tmp[n++] = (char)('0' + (u % 10));
    u = u / 10;
  }
  if (neg) {
    buf[0] = '-';
    buf[1 + n] = '\0';
    {
      int i = 0;
      while (i < n) {
        buf[1 + i] = tmp[n - 1 - i];
        i++;
      }
    }
    return buf;
  }
  buf[n] = '\0';
  {
    int i = 0;
    while (i < n) {
      buf[i] = tmp[n - 1 - i];
      i++;
    }
  }
  return buf;
}

static char *from_hex(char *buf, unsigned long v, int upper_case) {
  char digits[16];
  int n = 0;
  int i = 0;
  const char *hex = upper_case ? "0123456789ABCDEF" : "0123456789abcdef";
  while (i < 16) {
    digits[i] = hex[i];
    i++;
  }
  if (v == 0) {
    buf[0] = '0';
    buf[1] = '\0';
    return buf;
  }
  while (v != 0) {
    buf[n++] = digits[v & 15];
    v = v >> 4;
  }
  buf[n] = '\0';
  reverse(buf);
  return buf;
}

static size_t count_char(const char *s, int c) {
  size_t n = 0;
  while (*s != '\0') {
    if (*s == (char)c) {
      n++;
    }
    s++;
  }
  return n;
}

static size_t count_word(const char *s, const char *word) {
  size_t n = slen(word);
  size_t count = 0;
  if (n == 0) {
    return 0;
  }
  while (*s != '\0') {
    if (sncmp(s, word, n) == 0) {
      int left_ok = s == (const char *)0 ? 0 : 1;
      const char *p = s;
      if (p > (const char *)0) {
        left_ok = 1;
      }
      count++;
      s += n;
    } else {
      s++;
    }
  }
  return count;
}

static size_t split(char *s, char sep, char **out, size_t max) {
  size_t n = 0;
  char *p = s;
  if (max == 0) {
    return 0;
  }
  out[n++] = p;
  while (*p != '\0') {
    if (*p == sep) {
      *p = '\0';
      if (n < max) {
        out[n++] = p + 1;
      }
    }
    p++;
  }
  return n;
}

static char *find_longest_word(char *s, char *best, size_t cap) {
  size_t best_len = 0;
  char *p = s;
  if (cap == 0) {
    return best;
  }
  best[0] = '\0';
  while (*p != '\0') {
    while (*p != '\0' && !is_alpha(*p)) {
      p++;
    }
    if (*p == '\0') {
      break;
    }
    {
      char *start = p;
      size_t len;
      while (*p != '\0' && is_alpha(*p)) {
        p++;
      }
      len = (size_t)(p - start);
      if (len > best_len) {
        size_t k = 0;
        while (k < len && k + 1 < cap) {
          best[k] = start[k];
          k++;
        }
        best[k] = '\0';
        best_len = len;
      }
    }
  }
  return best;
}

struct WordCount {
  char word[32];
  int count;
};

static void word_counts(const char *s, struct WordCount *wc, int cap, int *out_n) {
  int n = 0;
  const char *p = s;
  while (*p != '\0') {
    while (*p != '\0' && !is_alpha(*p)) {
      p++;
    }
    if (*p == '\0') {
      break;
    }
    {
      const char *start = p;
      size_t len;
      int i;
      while (*p != '\0' && is_alpha(*p)) {
        p++;
      }
      len = (size_t)(p - start);
      if (len >= 32) {
        len = 31;
      }
      for (i = 0; i < n; i++) {
        if (slen(wc[i].word) == len && sncmp(wc[i].word, start, len) == 0) {
          wc[i].count++;
          break;
        }
      }
      if (i == n) {
        if (n < cap) {
          size_t k = 0;
          while (k < len) {
            wc[n].word[k] = start[k];
            k++;
          }
          wc[n].word[k] = '\0';
          wc[n].count = 1;
          n++;
        }
      }
    }
  }
  *out_n = n;
}

static void swap_char(char *a, char *b) {
  char t = *a;
  *a = *b;
  *b = t;
}

static void sort_chars(char *s) {
  size_t n = slen(s);
  size_t i;
  for (i = 0; i < n; i++) {
    size_t j;
    for (j = i + 1; j < n; j++) {
      if (s[j] < s[i]) {
        swap_char(&s[i], &s[j]);
      }
    }
  }
}

static int is_palindrome(const char *s) {
  size_t i = 0;
  size_t j = slen(s);
  if (j == 0) {
    return 1;
  }
  j--;
  while (i < j) {
    if (s[i] != s[j]) {
      return 0;
    }
    i++;
    j--;
  }
  return 1;
}

int main(void) {
  char buf[256];
  char buf2[256];
  char tmp[256];
  char *parts[16];
  struct WordCount wc[16];
  int nwc = 0;
  int i;
  char *p;
  printf("len=%lu cmp=%d,%d,%d\n", slen("hello"), scmp("abc", "abd"), scmp("same", "same"), sncmp("abcdef", "abcxyz", 3));
  scpy(buf, "hello");
  scat(buf, ", ");
  scat(buf, "world");
  printf("cat=[%s] len=%lu\n", buf, slen(buf));
  sncpy(buf2, "abcdef", 6);
  sncat(buf2, "xy", 1);
  printf("sncpy=[%s]\n", buf2);
  {
    const char *ban = "banana";
    printf("chr=%ld rchr=%ld str=%ld\n", schr(ban, 'n') - ban, srchr(ban, 'n') - ban, sstr(ban, "na") - ban);
  }
  memcpy_(tmp, "abcdef", 6);
  tmp[6] = '\0';
  memmove_(tmp + 2, tmp, 4);
  tmp[6] = '\0';
  printf("mem=[%s] cmp=%d\n", tmp, memcmp_("abc", "abd", 3));
  memset_(buf, '.', 5);
  buf[5] = '\0';
  printf("memset=[%s]\n", buf);
  scpy(buf, "  Hello, World!  ");
  printf("trim=[%s]\n", trim(buf));
  upper(buf);
  printf("upper=[%s]\n", buf);
  lower(buf);
  printf("lower=[%s]\n", buf);
  printf("int=%d,%d,%d\n", to_int(" -12345xyz"), to_int("+77"), to_int("0"));
  printf("skip=[%s]\n", skip_int("  -42abc"));
  printf("from=%s %s %s\n", from_int(tmp, -98765), from_int(buf, 123456), from_int(buf2, 0));
  printf("hex=%s %s\n", from_hex(tmp, 0x1234abcdUL, 1), from_hex(buf, 0xdeadbeefUL, 0));
  printf("cnt=%lu,%lu\n", count_char("mississippi", 's'), count_word("the cat the mat the", "the"));
  scpy(buf, "the,cat,the,mat,the");
  i = (int)split(buf, ',', parts, 16);
  printf("split n=%d:", i);
  for (p = parts[0]; p < parts[0] + 0; p++) {
  }
  {
    int k;
    for (k = 0; k < i; k++) {
      printf(" [%s]", parts[k]);
    }
  }
  printf("\n");
  scpy(buf, "a bb ccc dd ee");
  find_longest_word(buf, tmp, 256);
  printf("longest=[%s]\n", tmp);
  word_counts("to be or not to be that is the question to be", wc, 16, &nwc);
  printf("wc n=%d", nwc);
  for (i = 0; i < nwc; i++) {
    if (wc[i].count > 1) {
      printf(" %s=%d", wc[i].word, wc[i].count);
    }
  }
  printf("\n");
  scpy(buf, "dcba");
  sort_chars(buf);
  printf("sort=[%s]\n", buf);
  printf("pal=%d,%d,%d\n", is_palindrome("racecar"), is_palindrome("abba"), is_palindrome("abcd"));
  {
    char *p2 = buf;
    int r = 0;
    while (*p2 != '\0') {
      r = r * 31 + *p2;
      p2++;
    }
    printf("hash=%d\n", r & 65535);
  }
  return 0;
}
