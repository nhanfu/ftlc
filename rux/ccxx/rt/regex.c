/* The engine of <regex> in the Rux C++ path: the ECMAScript grammar, compiled to a program that a backtracking
   matcher runs. A repetition that consumed nothing is not tried again, so a pattern like (a*)* ends. */
#include <stdlib.h>
#include <string.h>

enum { N_CHAR, N_ANY, N_CLASS, N_BOL, N_EOL, N_WORDB, N_NWORDB, N_CAT, N_ALT, N_GROUP, N_REP, N_BACKREF, N_LOOK, N_EMPTY };
enum { I_CHAR, I_ANY, I_CLASS, I_BOL, I_EOL, I_WORDB, I_NWORDB, I_SPLIT, I_JMP, I_SAVE, I_MARK, I_CHECK, I_CLEAR, I_BACKREF, I_LOOK, I_MATCH };

/* a: the first child, the character, the class or the group; b: the second child; greedy doubles as "negated" */
typedef struct { int type, a, b, min, max, greedy, lo, hi; } Node;
typedef struct { int op, x, y; } Ins;
typedef struct { unsigned char bits[32]; } Set;

typedef struct {
  char *pat;
  long len;
  int icase, groups, marks;
  Ins *code;
  int ncode, capcode;
  Set *sets;
  int nsets, capsets;
  /* while compiling */
  long at;
  int bad;
  Node *nodes;
  int nnodes, capnodes;
} Re;

static void *grow(void *p, int *cap, int need, size_t size) {
  if (need <= *cap) return p;
  *cap = need * 2 + 16;
  p = realloc(p, (size_t)*cap * size);
  if (!p) abort();
  return p;
}

static int node(Re *r, int type, int a, int b) {
  Node *n;
  r->nodes = grow(r->nodes, &r->capnodes, r->nnodes + 1, sizeof(Node));
  n = &r->nodes[r->nnodes];
  memset(n, 0, sizeof *n);
  n->type = type;
  n->a = a;
  n->b = b;
  return r->nnodes++;
}

static int new_set(Re *r) {
  r->sets = grow(r->sets, &r->capsets, r->nsets + 1, sizeof(Set));
  memset(&r->sets[r->nsets], 0, sizeof(Set));
  return r->nsets++;
}
static void add(Set *s, int c) { s->bits[(c & 255) >> 3] |= (unsigned char)(1 << (c & 7)); }
static int has(const Set *s, int c) { return s->bits[(c & 255) >> 3] >> (c & 7) & 1; }

static int is_word(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'; }
static int is_digit(int c) { return c >= '0' && c <= '9'; }
static int is_space(int c) { return c == ' ' || (c >= '\t' && c <= '\r'); }
static int is_upper(int c) { return c >= 'A' && c <= 'Z'; }
static int is_lower(int c) { return c >= 'a' && c <= 'z'; }
static int is_alpha(int c) { return is_upper(c) || is_lower(c); }
static int is_alnum(int c) { return is_alpha(c) || is_digit(c); }
static int is_punct(int c) { return c > 32 && c < 127 && !is_alnum(c); }
static int is_xdigit(int c) { return is_digit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'); }
static int lower(int c) { return is_upper(c) ? c + 32 : c; }
static int upper(int c) { return is_lower(c) ? c - 32 : c; }

static void add_kind(Set *s, int (*is)(int), int negated) {
  for (int c = 0; c < 256; c++)
    if ((is(c) != 0) != negated) add(s, c);
}

/* \d \w \s and their complements */
static int class_escape(Set *s, int c) {
  switch (c) {
  case 'd': case 'D': add_kind(s, is_digit, c == 'D'); return 1;
  case 'w': case 'W': add_kind(s, is_word, c == 'W'); return 1;
  case 's': case 'S': add_kind(s, is_space, c == 'S'); return 1;
  }
  return 0;
}

static int peek(Re *r) { return r->at < r->len ? (unsigned char)r->pat[r->at] : -1; }
static int take(Re *r) { return r->at < r->len ? (unsigned char)r->pat[r->at++] : -1; }

static int hex(Re *r, int n) {
  int v = 0;
  while (n--) {
    int c = take(r);
    if (!is_xdigit(c)) { r->bad = 1; return 0; }
    v = v * 16 + (is_digit(c) ? c - '0' : lower(c) - 'a' + 10);
  }
  return v;
}

/* the character an escape stands for, the backslash already read */
static int char_escape(Re *r, int c) {
  switch (c) {
  case 'n': return '\n';
  case 't': return '\t';
  case 'r': return '\r';
  case 'f': return '\f';
  case 'v': return '\v';
  case '0': return 0;
  case 'x': return hex(r, 2);
  case 'u': return hex(r, 4) & 255;
  case 'c': return take(r) & 31;
  }
  if (c < 0 || is_alnum(c)) r->bad = 1;
  return c;
}

/* one member of a bracket class: its character, or -1 for a whole set that has been added */
static int member(Re *r, Set *s) {
  static const struct { const char *name; int (*is)(int); } posix[] = {
    {"alpha", is_alpha}, {"digit", is_digit}, {"alnum", is_alnum}, {"space", is_space}, {"upper", is_upper},
    {"lower", is_lower}, {"punct", is_punct}, {"xdigit", is_xdigit}, {"w", is_word}, {"d", is_digit}, {"s", is_space}};
  int c = take(r);
  if (c == '[' && peek(r) == ':') {
    for (int i = 0; i < (int)(sizeof posix / sizeof posix[0]); i++) {
      long n = (long)strlen(posix[i].name);
      if (r->at + n + 3 <= r->len && !memcmp(r->pat + r->at + 1, posix[i].name, (size_t)n) && r->pat[r->at + n + 1] == ':' &&
          r->pat[r->at + n + 2] == ']') {
        add_kind(s, posix[i].is, 0);
        r->at += n + 3;
        return -1;
      }
    }
    r->bad = 1;
    return -1;
  }
  if (c != '\\') return c;
  c = take(r);
  if (class_escape(s, c)) return -1;
  if (c == 'b') return '\b';
  return char_escape(r, c);
}

static int bracket(Re *r) {
  int id = new_set(r), negated = 0;
  Set s;
  memset(&s, 0, sizeof s);
  if (peek(r) == '^') { take(r); negated = 1; }
  while (peek(r) != ']') {
    int a, b;
    if (peek(r) < 0 || r->bad) { r->bad = 1; return 0; }
    a = member(r, &s);
    if (a < 0) continue;
    if (peek(r) == '-' && r->at + 1 < r->len && r->pat[r->at + 1] != ']') {
      take(r);
      b = member(r, &s);
      if (b < a) { r->bad = 1; return 0; }
      for (; a <= b; a++) add(&s, a);
    } else
      add(&s, a);
  }
  take(r);
  if (r->icase)
    for (int c = 0; c < 256; c++)
      if (has(&s, c)) { add(&s, lower(c)); add(&s, upper(c)); }
  if (negated)
    for (int i = 0; i < 32; i++) s.bits[i] = (unsigned char)~s.bits[i];
  r->sets[id] = s;
  return node(r, N_CLASS, id, 0);
}

static int alternatives(Re *r);

static int atom(Re *r) {
  int c = take(r), n;
  switch (c) {
  case '.': return node(r, N_ANY, 0, 0);
  case '^': return node(r, N_BOL, 0, 0);
  case '$': return node(r, N_EOL, 0, 0);
  case '[': return bracket(r);
  case '(': {
    int group = 0, look = 0, negated = 0;
    if (peek(r) == '?') {
      take(r);
      c = take(r);
      if (c == '=' || c == '!') { look = 1; negated = c == '!'; }
      else if (c != ':') { r->bad = 1; return 0; }
    } else
      group = ++r->groups;
    n = alternatives(r);
    if (take(r) != ')') { r->bad = 1; return 0; }
    if (look) {
      n = node(r, N_LOOK, n, 0);
      r->nodes[n].greedy = negated;
    } else if (group) {
      n = node(r, N_GROUP, n, group);
    }
    return n;
  }
  case ')': case '*': case '+': case '?': case '{': r->bad = 1; return 0;
  case '\\': {
    int id;
    c = take(r);
    if (c == 'b') return node(r, N_WORDB, 0, 0);
    if (c == 'B') return node(r, N_NWORDB, 0, 0);
    if (c >= '1' && c <= '9') {
      n = c - '0';
      while (is_digit(peek(r))) n = n * 10 + take(r) - '0';
      return node(r, N_BACKREF, n, 0);
    }
    if (c >= 0 && strchr("dDwWsS", c) && c) {
      id = new_set(r);
      class_escape(&r->sets[id], c);
      return node(r, N_CLASS, id, 0);
    }
    return node(r, N_CHAR, char_escape(r, c), 0);
  }
  }
  return node(r, N_CHAR, c, 0);
}

static int number(Re *r) {
  int n = 0;
  if (!is_digit(peek(r))) { r->bad = 1; return 0; }
  while (is_digit(peek(r))) {
    n = n * 10 + take(r) - '0';
    if (n > 1000) { r->bad = 1; return 0; }
  }
  return n;
}

static int repeated(Re *r) {
  int first = r->groups, n = atom(r);
  for (;;) {
    int c = peek(r), min = 0, max = -1, type;
    if (r->bad) return n;
    if (c == '*') take(r);
    else if (c == '+') { take(r); min = 1; }
    else if (c == '?') { take(r); max = 1; }
    else if (c == '{') {
      take(r);
      min = number(r);
      max = min;
      if (peek(r) == ',') {
        take(r);
        max = peek(r) == '}' ? -1 : number(r);
      }
      if (take(r) != '}' || (max >= 0 && max < min)) { r->bad = 1; return n; }
    } else
      return n;
    type = r->nodes[n].type;
    if (type == N_BOL || type == N_EOL || type == N_WORDB || type == N_NWORDB || type == N_REP) { r->bad = 1; return n; }
    n = node(r, N_REP, n, 0);
    r->nodes[n].min = min;
    r->nodes[n].max = max;
    r->nodes[n].greedy = 1;
    r->nodes[n].lo = first + 1;
    r->nodes[n].hi = r->groups;
    if (peek(r) == '?') { take(r); r->nodes[n].greedy = 0; }
  }
}

static int sequence(Re *r) {
  int n = node(r, N_EMPTY, 0, 0);
  while (!r->bad && peek(r) >= 0 && peek(r) != '|' && peek(r) != ')') {
    int m = repeated(r);
    n = node(r, N_CAT, n, m);
  }
  return n;
}

static int alternatives(Re *r) {
  int n = sequence(r);
  while (!r->bad && peek(r) == '|') {
    int m;
    take(r);
    m = sequence(r);
    n = node(r, N_ALT, n, m);
  }
  return n;
}

static int emit(Re *r, int op, int x, int y) {
  if (r->ncode >= 100000) { r->bad = 1; return 0; }
  r->code = grow(r->code, &r->capcode, r->ncode + 1, sizeof(Ins));
  r->code[r->ncode].op = op;
  r->code[r->ncode].x = x;
  r->code[r->ncode].y = y;
  return r->ncode++;
}

/* SPLIT tries x first */
static void split(Re *r, int at, int body, int out, int greedy) {
  r->code[at].x = greedy ? body : out;
  r->code[at].y = greedy ? out : body;
}

static void gen(Re *r, int at) {
  Node n = r->nodes[at];
  int s, j;
  if (r->bad) return;
  switch (n.type) {
  case N_EMPTY: break;
  case N_CHAR: emit(r, I_CHAR, r->icase ? lower(n.a) : n.a, 0); break;
  case N_ANY: emit(r, I_ANY, 0, 0); break;
  case N_CLASS: emit(r, I_CLASS, n.a, 0); break;
  case N_BOL: emit(r, I_BOL, 0, 0); break;
  case N_EOL: emit(r, I_EOL, 0, 0); break;
  case N_WORDB: emit(r, I_WORDB, 0, 0); break;
  case N_NWORDB: emit(r, I_NWORDB, 0, 0); break;
  case N_BACKREF:
    if (n.a > r->groups) r->bad = 1;
    emit(r, I_BACKREF, n.a, 0);
    break;
  case N_CAT: {
    /* the left spine is as long as the pattern: walk it rather than recurse down it */
    int *parts = 0, cap = 0, k = 0;
    while (r->nodes[at].type == N_CAT) {
      parts = grow(parts, &cap, k + 1, sizeof(int));
      parts[k++] = r->nodes[at].b;
      at = r->nodes[at].a;
    }
    gen(r, at);
    while (k) gen(r, parts[--k]);
    free(parts);
    break;
  }
  case N_ALT:
    s = emit(r, I_SPLIT, 0, 0);
    gen(r, n.a);
    j = emit(r, I_JMP, 0, 0);
    split(r, s, s + 1, r->ncode, 1);
    gen(r, n.b);
    r->code[j].x = r->ncode;
    break;
  case N_GROUP:
    emit(r, I_SAVE, 2 * n.b, 0);
    gen(r, n.a);
    emit(r, I_SAVE, 2 * n.b + 1, 0);
    break;
  case N_LOOK:
    s = emit(r, I_LOOK, 0, n.greedy);
    gen(r, n.a);
    emit(r, I_MATCH, 1, 0);
    r->code[s].x = r->ncode;
    break;
  case N_REP: {
    int i, optional, mark;
    for (i = 0; i < n.min && !r->bad; i++) {
      if (n.hi >= n.lo) emit(r, I_CLEAR, n.lo, n.hi);
      gen(r, n.a);
    }
    optional = n.max < 0 ? 1 : n.max - n.min;
    {
      int *splits = 0, cap = 0;
      for (i = 0; i < optional && !r->bad; i++) {
        splits = grow(splits, &cap, i + 1, sizeof(int));
        splits[i] = emit(r, I_SPLIT, 0, 0);
        mark = r->marks++;
        emit(r, I_MARK, mark, 0);
        if (n.hi >= n.lo) emit(r, I_CLEAR, n.lo, n.hi);
        gen(r, n.a);
        emit(r, I_CHECK, mark, 0);
        if (n.max < 0) emit(r, I_JMP, splits[i], 0);
      }
      for (i = 0; i < optional && !r->bad; i++) split(r, splits[i], splits[i] + 1, r->ncode, n.greedy);
      free(splits);
    }
    break;
  }
  }
}

void __cxxrt_re_free(void *p) {
  Re *r = p;
  if (!r) return;
  free(r->pat);
  free(r->code);
  free(r->sets);
  free(r->nodes);
  free(r);
}

/* 0 for a pattern that is not well formed */
void *__cxxrt_re_compile(const char *pat, long n, int icase) {
  Re *r = calloc(1, sizeof *r);
  int root;
  if (!r) abort();
  r->pat = malloc((size_t)n + 1);
  if (!r->pat) abort();
  memcpy(r->pat, pat, (size_t)n);
  r->pat[n] = 0;
  r->len = n;
  r->icase = icase;
  root = alternatives(r);
  if (r->at < r->len) r->bad = 1;
  if (!r->bad) {
    emit(r, I_SAVE, 0, 0);
    gen(r, root);
    emit(r, I_SAVE, 1, 0);
    emit(r, I_MATCH, 0, 0);
  }
  if (r->bad) {
    __cxxrt_re_free(r);
    return 0;
  }
  return r;
}

void *__cxxrt_re_copy(const void *p) {
  const Re *r = p;
  return r ? __cxxrt_re_compile(r->pat, r->len, r->icase) : 0;
}
int __cxxrt_re_groups(const void *p) { return p ? ((const Re *)p)->groups : 0; }

/* what to do on failure: kind 0 resumes at pc and sp, kind 1 puts a register back */
typedef struct { int kind, pc; long v; } Back;

typedef struct {
  const Re *r;
  const char *s;
  long n, from;
  int flags;
  long *reg; /* the captures, then the marks */
  Back *back;
  int nback, capback;
} Run;

static void push(Run *m, int kind, int pc, long v) {
  m->back = grow(m->back, &m->capback, m->nback + 1, sizeof(Back));
  m->back[m->nback].kind = kind;
  m->back[m->nback].pc = pc;
  m->back[m->nback].v = v;
  m->nback++;
}
static void set(Run *m, int i, long v) {
  push(m, 1, i, m->reg[i]);
  m->reg[i] = v;
}

enum { F_ANCHORED = 1, F_NOT_EMPTY = 2, F_WHOLE = 4 };

static int boundary(Run *m, long sp) {
  int a = sp > 0 && is_word((unsigned char)m->s[sp - 1]);
  int b = sp < m->n && is_word((unsigned char)m->s[sp]);
  return a != b;
}

/* runs from pc at sp: 1 at a MATCH, with the registers of the path that got there */
static int run(Run *m, int pc, long sp) {
  const Re *r = m->r;
  int base = m->nback, marks = 2 * (r->groups + 1);
  for (;;) {
    const Ins *i = &r->code[pc];
    switch (i->op) {
    case I_CHAR: {
      int c;
      if (sp >= m->n) goto fail;
      c = (unsigned char)m->s[sp];
      if ((r->icase ? lower(c) : c) != i->x) goto fail;
      sp++, pc++;
      continue;
    }
    case I_ANY:
      if (sp >= m->n || m->s[sp] == '\n' || m->s[sp] == '\r') goto fail;
      sp++, pc++;
      continue;
    case I_CLASS:
      if (sp >= m->n || !has(&r->sets[i->x], (unsigned char)m->s[sp])) goto fail;
      sp++, pc++;
      continue;
    case I_BOL: if (sp != 0) goto fail; pc++; continue;
    case I_EOL: if (sp != m->n) goto fail; pc++; continue;
    case I_WORDB: if (!boundary(m, sp)) goto fail; pc++; continue;
    case I_NWORDB: if (boundary(m, sp)) goto fail; pc++; continue;
    case I_SPLIT:
      push(m, 0, i->y, sp);
      pc = i->x;
      continue;
    case I_JMP: pc = i->x; continue;
    case I_SAVE: set(m, i->x, sp); pc++; continue;
    case I_MARK: set(m, marks + i->x, sp); pc++; continue;
    case I_CHECK: if (m->reg[marks + i->x] == sp) goto fail; pc++; continue;
    case I_CLEAR:
      for (int g = i->x; g <= i->y; g++) {
        set(m, 2 * g, -1);
        set(m, 2 * g + 1, -1);
      }
      pc++;
      continue;
    case I_BACKREF: {
      long a = m->reg[2 * i->x], b = m->reg[2 * i->x + 1], k;
      if (a >= 0 && b >= 0) {
        if (b - a > m->n - sp) goto fail;
        for (k = 0; k < b - a; k++) {
          int x = (unsigned char)m->s[a + k], y = (unsigned char)m->s[sp + k];
          if (r->icase ? lower(x) != lower(y) : x != y) goto fail;
        }
        sp += b - a;
      }
      pc++;
      continue;
    }
    case I_LOOK: {
      int before = m->nback, found = run(m, pc + 1, sp);
      if (found && i->y) {
        /* a negative one leaves no captures behind */
        while (m->nback > before) {
          Back *b = &m->back[--m->nback];
          if (b->kind) m->reg[b->pc] = b->v;
        }
      } else if (found) {
        /* a positive one is not tried again: keep only what restores its captures */
        int w = before;
        for (int k = before; k < m->nback; k++)
          if (m->back[k].kind) m->back[w++] = m->back[k];
        m->nback = w;
      }
      if (found == i->y) goto fail;
      pc = i->x;
      continue;
    }
    case I_MATCH:
      if (!i->x) {
        if ((m->flags & F_WHOLE) && sp != m->n) goto fail;
        if ((m->flags & F_NOT_EMPTY) && sp == m->reg[0]) goto fail;
      }
      return 1;
    }
  fail:
    for (;;) {
      Back *b;
      if (m->nback == base) return 0;
      b = &m->back[--m->nback];
      if (b->kind) {
        m->reg[b->pc] = b->v;
        continue;
      }
      pc = b->pc;
      sp = b->v;
      break;
    }
  }
}

/* searches s from `from`; out gets 2 * (groups + 1) offsets, -1 for a group that took no part */
int __cxxrt_re_search(const void *p, const char *s, long n, long from, int flags, long *out) {
  const Re *r = p;
  Run m;
  int nreg, found = 0;
  long at;
  if (!r) return 0;
  memset(&m, 0, sizeof m);
  m.r = r;
  m.s = s;
  m.n = n;
  m.flags = flags;
  nreg = 2 * (r->groups + 1) + r->marks;
  m.reg = malloc((size_t)nreg * sizeof(long));
  if (!m.reg) abort();
  for (at = from; at <= n && !found; at++) {
    for (int i = 0; i < nreg; i++) m.reg[i] = -1;
    m.nback = 0;
    found = run(&m, 0, at);
    if (flags & F_ANCHORED) break;
  }
  if (found && out) memcpy(out, m.reg, (size_t)(2 * (r->groups + 1)) * sizeof(long));
  free(m.reg);
  free(m.back);
  return found;
}

typedef struct { char *p; long n, cap; } Buf;
static void put(Buf *b, const char *s, long n) {
  if (b->n + n + 1 > b->cap) {
    b->cap = (b->n + n + 1) * 2;
    b->p = realloc(b->p, (size_t)b->cap);
    if (!b->p) abort();
  }
  memcpy(b->p + b->n, s, (size_t)n);
  b->n += n;
  b->p[b->n] = 0;
}

static void group(Buf *b, const char *s, const long *c, int g) {
  if (c[2 * g] >= 0) put(b, s + c[2 * g], c[2 * g + 1] - c[2 * g]);
}

/* every match replaced by fmt ($1, $&, $`, $', $$): a malloc'd string of *len characters */
char *__cxxrt_re_replace(const void *p, const char *s, long n, const char *fmt, long fn, long *len) {
  const Re *r = p;
  Buf b = {0, 0, 0};
  long from = 0, done = 0, *c = malloc((size_t)(2 * (__cxxrt_re_groups(p) + 1)) * sizeof(long));
  int flags = 0;
  if (!c) abort();
  put(&b, "", 0);
  while (from <= n) {
    long a, e;
    if (!__cxxrt_re_search(r, s, n, from, flags, c)) {
      /* after an empty match: no other one starts here, look further on */
      if (!flags) break;
      flags = 0;
      from++;
      continue;
    }
    a = c[0], e = c[1];
    put(&b, s + done, a - done);
    for (long i = 0; i < fn; i++) {
      int d = i + 1 < fn ? (unsigned char)fmt[i + 1] : 0;
      if (fmt[i] != '$') put(&b, fmt + i, 1);
      else if (d == '$') put(&b, "$", 1), i++;
      else if (d == '&') group(&b, s, c, 0), i++;
      else if (d == '`') put(&b, s, a), i++;
      else if (d == '\'') put(&b, s + e, n - e), i++;
      else if (is_digit(d)) {
        int g = d - '0';
        i++;
        if (i + 1 < fn && is_digit((unsigned char)fmt[i + 1]) && g * 10 + fmt[i + 1] - '0' <= r->groups)
          g = g * 10 + fmt[++i] - '0';
        if (g <= r->groups) group(&b, s, c, g);
      } else
        put(&b, "$", 1);
    }
    done = e;
    from = e;
    flags = a == e ? F_ANCHORED | F_NOT_EMPTY : 0;
  }
  put(&b, s + done, n - done);
  free(c);
  *len = b.n;
  return b.p;
}
