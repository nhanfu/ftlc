#include <stdio.h>
#include <string.h>

static int matchhere(const char *re, const char *text);

static int matchstar(int c, const char *re, const char *text) {
  const char *t = text;
  do {
    if (matchhere(re, t)) return 1;
  } while (*t && (*t++ == c || c == '.'));
  return 0;
}

static int matchplus(int c, const char *re, const char *text) {
  while (*text && (*text == c || c == '.')) {
    text++;
    if (matchhere(re, text)) return 1;
  }
  return 0;
}

static int matchhere(const char *re, const char *text) {
  if (re[0] == 0) return 1;
  if (re[1] == '*') return matchstar(re[0], re + 2, text);
  if (re[1] == '+') return matchplus(re[0], re + 2, text);
  if (re[1] == '?') {
    if (matchhere(re + 2, text)) return 1;
    if (*text && (re[0] == '.' || *text == re[0])) return matchhere(re + 2, text + 1);
    return 0;
  }
  if (re[0] == '^') return matchhere(re + 1, text);
  if (re[0] == '$' && re[1] == 0) return *text == 0;
  if (*text && (re[0] == '.' || re[0] == *text)) return matchhere(re + 1, text + 1);
  return 0;
}

static int search(const char *re, const char *text) {
  if (re[0] == '^') return matchhere(re + 1, text);
  const char *t = text;
  do {
    if (matchhere(re, t)) return 1;
  } while (*t++);
  return 0;
}

static int find_sub(const char *re, const char *text, int *start, int *end) {
  for (int i = 0; text[i]; i++) {
    for (int j = i; text[j] || j == i; j++) {
      char tmp[128];
      int len = j - i;
      if (len >= (int)sizeof tmp) break;
      memcpy(tmp, text + i, (size_t)len);
      tmp[len] = 0;
      if (matchhere(re, tmp) && matchhere("$", text + j)) {
        *start = i;
        *end = j;
        return 1;
      }
    }
  }
  return 0;
}

int main(void) {
  const char *tests[][2] = {
    {"abc", "xxabcyy"}, {"^abc$", "abc"}, {"a*b", "aaab"}, {"a.c", "axc"},
    {"colou?r", "color"}, {"colou?r", "colour"}, {"a+b", "aaab"}, {"a+b", "+b"},
    {"^$", ""}, {"hello$", "say hello"}, {"[", "x"}, {"x.y*z", "xayyzz"}
  };
  for (int i = 0; i < 12; i++) {
    printf("%d:%d ", i, search(tests[i][0], tests[i][1]));
  }
  putchar('\n');
  const char *words[] = {"alpha", "beta", "gamma", "delta", "epsilon"};
  for (int i = 0; i < 5; i++) {
    printf("%s=%d%d ", words[i], search("a$", words[i]), search("^a", words[i]));
  }
  putchar('\n');
  int s = 0, e = 0;
  int ok = find_sub("a+b", "xxaaabyy", &s, &e);
  printf("sub=%d %d %d\n", ok, s, e);
  return 0;
}
