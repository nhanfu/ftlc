#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum { J_NULL, J_BOOL, J_NUM, J_STR, J_ARR, J_OBJ } JKind;

typedef struct JVal JVal;
typedef struct {
  char *key;
  JVal *val;
} JMember;

struct JVal {
  JKind kind;
  long long num;
  char *str;
  JVal **items;
  JMember *members;
  int count;
};

static const char *P;

static void skip_ws(void) {
  while (*P == ' ' || *P == '\t' || *P == '\n' || *P == '\r') P++;
}

static JVal *parse_value(void);

static char *parse_string(void) {
  if (*P != '"') return NULL;
  P++;
  size_t cap = 16, n = 0;
  char *s = (char *)malloc(cap);
  if (!s) return NULL;
  while (*P && *P != '"') {
    char c = *P++;
    if (c == '\\') {
      char e = *P++;
      if (e == 'n') c = '\n';
      else if (e == 't') c = '\t';
      else if (e == 'r') c = '\r';
      else if (e == 'b') c = '\b';
      else if (e == 'f') c = '\f';
      else if (e == 'u') {
        int cp = 0;
        for (int i = 0; i < 4; i++) {
          char h = *P++;
          cp <<= 4;
          if (h >= '0' && h <= '9') cp |= h - '0';
          else if (h >= 'a' && h <= 'f') cp |= h - 'a' + 10;
          else if (h >= 'A' && h <= 'F') cp |= h - 'A' + 10;
        }
        c = (char)(cp & 255);
      } else c = e;
    }
    if (n + 2 > cap) {
      cap *= 2;
      char *ns = (char *)realloc(s, cap);
      if (!ns) { free(s); return NULL; }
      s = ns;
    }
    s[n++] = c;
  }
  if (*P != '"') { free(s); return NULL; }
  P++;
  s[n] = 0;
  return s;
}

static JVal *new_val(JKind k) {
  JVal *v = (JVal *)calloc(1, sizeof(JVal));
  if (v) v->kind = k;
  return v;
}

static long long parse_number(void) {
  int neg = 0;
  if (*P == '-') { neg = 1; P++; }
  long long v = 0;
  while (isdigit((unsigned char)*P)) v = v * 10 + (*P++ - '0');
  if (*P == '.') {
    P++;
    while (isdigit((unsigned char)*P)) P++;
  }
  if (*P == 'e' || *P == 'E') {
    P++;
    if (*P == '+' || *P == '-') P++;
    while (isdigit((unsigned char)*P)) P++;
  }
  return neg ? -v : v;
}

static JVal *parse_array(void) {
  JVal *a = new_val(J_ARR);
  if (!a) return NULL;
  P++;
  skip_ws();
  if (*P == ']') { P++; return a; }
  int cap = 4;
  a->items = (JVal **)malloc((size_t)cap * sizeof(JVal *));
  for (;;) {
    skip_ws();
    JVal *v = parse_value();
    if (!v) return NULL;
    if (a->count == cap) {
      cap *= 2;
      a->items = (JVal **)realloc(a->items, (size_t)cap * sizeof(JVal *));
    }
    a->items[a->count++] = v;
    skip_ws();
    if (*P == ',') { P++; continue; }
    if (*P == ']') { P++; break; }
    return NULL;
  }
  return a;
}

static JVal *parse_object(void) {
  JVal *o = new_val(J_OBJ);
  if (!o) return NULL;
  P++;
  skip_ws();
  if (*P == '}') { P++; return o; }
  int cap = 4;
  o->members = (JMember *)malloc((size_t)cap * sizeof(JMember));
  for (;;) {
    skip_ws();
    char *key = parse_string();
    if (!key) return NULL;
    skip_ws();
    if (*P != ':') return NULL;
    P++;
    skip_ws();
    JVal *v = parse_value();
    if (!v) return NULL;
    if (o->count == cap) {
      cap *= 2;
      o->members = (JMember *)realloc(o->members, (size_t)cap * sizeof(JMember));
    }
    o->members[o->count].key = key;
    o->members[o->count].val = v;
    o->count++;
    skip_ws();
    if (*P == ',') { P++; continue; }
    if (*P == '}') { P++; break; }
    return NULL;
  }
  return o;
}

static JVal *parse_value(void) {
  skip_ws();
  if (!*P) return NULL;
  if (*P == '{') return parse_object();
  if (*P == '[') return parse_array();
  if (*P == '"') {
    JVal *v = new_val(J_STR);
    if (!v) return NULL;
    v->str = parse_string();
    if (!v->str) return NULL;
    return v;
  }
  if (!strncmp(P, "true", 4)) { P += 4; JVal *v = new_val(J_BOOL); if (v) v->num = 1; return v; }
  if (!strncmp(P, "false", 5)) { P += 5; JVal *v = new_val(J_BOOL); if (v) v->num = 0; return v; }
  if (!strncmp(P, "null", 4)) { P += 4; return new_val(J_NULL); }
  if (*P == '-' || isdigit((unsigned char)*P)) {
    JVal *v = new_val(J_NUM);
    if (v) v->num = parse_number();
    skip_ws();
    return v;
  }
  return NULL;
}

static long long digest(JVal *v, int depth) {
  if (!v) return 0;
  long long h = 1469598103934665603LL;
  h ^= (long long)v->kind;
  h *= 1099511628211LL;
  if (v->kind == J_NUM || v->kind == J_BOOL) {
    h = (h ^ v->num) * 1099511628211LL;
  } else if (v->kind == J_STR) {
    for (const unsigned char *p = (const unsigned char *)v->str; *p; p++) {
      h ^= *p;
      h *= 1099511628211LL;
    }
  } else if (v->kind == J_ARR) {
    h ^= v->count;
    for (int i = 0; i < v->count; i++) h = (h ^ digest(v->items[i], depth + 1)) * 1099511628211LL;
  } else if (v->kind == J_OBJ) {
    h ^= v->count;
    for (int i = 0; i < v->count; i++) {
      for (const unsigned char *p = (const unsigned char *)v->members[i].key; *p; p++) {
        h ^= *p;
        h *= 1099511628211LL;
      }
      h = (h ^ digest(v->members[i].val, depth + 1)) * 1099511628211LL;
    }
  }
  return h;
}

static void free_val(JVal *v) {
  if (!v) return;
  if (v->kind == J_STR) free(v->str);
  else if (v->kind == J_ARR) {
    for (int i = 0; i < v->count; i++) free_val(v->items[i]);
    free(v->items);
  } else if (v->kind == J_OBJ) {
    for (int i = 0; i < v->count; i++) {
      free(v->members[i].key);
      free_val(v->members[i].val);
    }
    free(v->members);
  }
  free(v);
}

int main(void) {
  const char *text =
    "{\"name\":\"rux\\tjson\",\"ok\":true,\"vals\":[1,-2,3,0,7,42],"
    "\"nested\":{\"a\":null,\"b\":false,\"c\":\"str\\\\ing\"},"
    "\"arr\":[[1,2],[3,4,5],[]]}";
  P = text;
  JVal *root = parse_value();
  if (!root) { puts("parse failed"); return 1; }
  printf("%d %d %lld\n", root->kind, root->count, digest(root, 0));
  for (int i = 0; i < root->count; i++) {
    printf("%s:%d ", root->members[i].key, root->members[i].val->kind);
  }
  putchar('\n');
  free_val(root);
  const char *bad = "[1,2,,3]";
  P = bad;
  JVal *b = parse_value();
  printf("bad=%d\n", b == NULL);
  free_val(b);
  return 0;
}
