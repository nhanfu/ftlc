#include <string.h>
#include "common.h"

struct Token tokens[MAX_TOKENS];
int n_tokens = 0;
char strings[MAX_STRINGS][MAX_STR];
int n_strings = 0;

static int is_digit(int c) {
  return c >= '0' && c <= '9';
}

static int is_alpha(int c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static int is_space(int c) {
  return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

static int find_char(const char *s, int c) {
  int i = 0;
  while (s[i]) {
    if (s[i] == c) return 1;
    i++;
  }
  return 0;
}

static void copy_text(char *dst, const char *src, int max) {
  int i = 0;
  while (src[i] && i < max - 1) {
    dst[i] = src[i];
    i++;
  }
  dst[i] = 0;
}

int str_intern(const char *s) {
  int i;
  for (i = 0; i < n_strings; i++) {
    if (strcmp(strings[i], s) == 0) return i;
  }
  if (n_strings >= MAX_STRINGS) return 0;
  copy_text(strings[n_strings], s, MAX_STR);
  n_strings++;
  return n_strings - 1;
}

static int keyword_kind(const char *s) {
  if (strcmp(s, "let") == 0) return TOK_LET;
  if (strcmp(s, "print") == 0) return TOK_PRINT;
  if (strcmp(s, "if") == 0) return TOK_IF;
  if (strcmp(s, "else") == 0) return TOK_ELSE;
  if (strcmp(s, "while") == 0) return TOK_WHILE;
  if (strcmp(s, "func") == 0) return TOK_FUNC;
  if (strcmp(s, "return") == 0) return TOK_RETURN;
  return TOK_ID;
}

static int add_token(int kind) {
  if (n_tokens >= MAX_TOKENS) return 0;
  tokens[n_tokens].kind = kind;
  tokens[n_tokens].num = 0;
  tokens[n_tokens].text[0] = 0;
  tokens[n_tokens].str_id = 0;
  n_tokens++;
  return n_tokens - 1;
}

static int lex_number(const char *src, int *posp) {
  int p = *posp;
  int val = 0;
  int digits = 0;
  while (is_digit(src[p])) {
    if (val < 100000000) val = val * 10 + (src[p] - '0');
    p++;
    digits++;
  }
  if (digits == 0) return 0;
  if (src[p] == 'x' || src[p] == 'X') return 0;
  *posp = p;
  if (n_tokens >= MAX_TOKENS) return 0;
  add_token(TOK_NUM);
  tokens[n_tokens - 1].num = val;
  return 1;
}

static int lex_ident(const char *src, int *posp) {
  int p = *posp;
  char buf[MAX_NAME];
  int n = 0;
  while (is_alpha(src[p]) || is_digit(src[p])) {
    if (n < MAX_NAME - 1) buf[n] = src[p];
    n++;
    p++;
  }
  buf[n < MAX_NAME ? n : MAX_NAME - 1] = 0;
  if (n >= MAX_NAME) return 0;
  *posp = p;
  if (n_tokens >= MAX_TOKENS) return 0;
  int k = keyword_kind(buf);
  add_token(k);
  copy_text(tokens[n_tokens - 1].text, buf, MAX_NAME);
  return 1;
}

static int lex_string(const char *src, int *posp) {
  int p = *posp + 1;
  char buf[MAX_STR];
  int n = 0;
  while (src[p] && src[p] != '"') {
    int c = src[p];
    if (c == '\\') {
      p++;
      c = src[p];
      if (c == 'n') c = '\n';
      else if (c == 't') c = '\t';
      else if (c == 'r') c = '\r';
      else if (c == '\\') c = '\\';
      else if (c == '"') c = '"';
      else if (c == '0') c = 0;
    }
    if (n < MAX_STR - 1) buf[n] = c;
    n++;
    p++;
  }
  if (src[p] != '"') return 0;
  buf[n < MAX_STR ? n : MAX_STR - 1] = 0;
  *posp = p + 1;
  if (n_tokens >= MAX_TOKENS) return 0;
  int sid = str_intern(buf);
  add_token(TOK_STR);
  tokens[n_tokens - 1].str_id = sid;
  return 1;
}

static int lex_operator(const char *src, int *posp) {
  int p = *posp;
  int c = src[p];
  int kind = 0;
  int advance = 1;
  if (c == '=' && src[p + 1] == '=') {
    kind = TOK_EQ;
    advance = 2;
  } else if (c == '!' && src[p + 1] == '=') {
    kind = TOK_NE;
    advance = 2;
  } else if (c == '<' && src[p + 1] == '=') {
    kind = TOK_LE;
    advance = 2;
  } else if (c == '>' && src[p + 1] == '=') {
    kind = TOK_GE;
    advance = 2;
  } else if (c == '&' && src[p + 1] == '&') {
    kind = TOK_AND;
    advance = 2;
  } else if (c == '|' && src[p + 1] == '|') {
    kind = TOK_OR;
    advance = 2;
  } else if (c == '!' && src[p + 1] != '=') {
    kind = TOK_NOT;
    advance = 1;
  } else if (find_char("+-*/%(){}[],;=<>", c)) {
    kind = c;
    advance = 1;
  }
  if (kind == 0) return 0;
  *posp = p + advance;
  if (n_tokens >= MAX_TOKENS) return 0;
  add_token(kind);
  return 1;
}

int lex_all(const char *src) {
  int p = 0;
  n_tokens = 0;
  n_strings = 0;
  while (src[p]) {
    int c = src[p];
    if (is_space(c)) {
      p++;
      continue;
    }
    if (c == '/' && src[p + 1] == '/') {
      p += 2;
      while (src[p] && src[p] != '\n') p++;
      continue;
    }
    if (c == '/' && src[p + 1] == '*') {
      p += 2;
      while (src[p] && !(src[p] == '*' && src[p + 1] == '/')) p++;
      if (src[p]) p += 2;
      continue;
    }
    if (is_digit(c)) {
      if (!lex_number(src, &p)) return 0;
      continue;
    }
    if (is_alpha(c)) {
      if (!lex_ident(src, &p)) return 0;
      continue;
    }
    if (c == '"') {
      if (!lex_string(src, &p)) return 0;
      continue;
    }
    if (!lex_operator(src, &p)) return 0;
  }
  if (n_tokens >= MAX_TOKENS) return 0;
  add_token(TOK_EOF);
  return 1;
}
