int printf(const char *fmt, ...);
int putchar(int c);

static unsigned long slen(const char *s) {
  unsigned long n = 0;
  while (s[n] != '\0') {
    n++;
  }
  return n;
}

static int scmp(const char *a, const char *b) {
  while (*a != '\0' && *a == *b) {
    a++;
    b++;
  }
  return (unsigned char)*a - (unsigned char)*b;
}

static int is_digit(char c) {
  return c >= '0' && c <= '9';
}

static int is_alpha(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static int is_alnum(char c) {
  return is_alpha(c) || is_digit(c);
}

enum TokKind {
  T_EOF = 0,
  T_NUM,
  T_ID,
  T_PLUS,
  T_MINUS,
  T_STAR,
  T_SLASH,
  T_PERCENT,
  T_LP,
  T_RP,
  T_ASSIGN,
  T_SEMI,
  T_LT,
  T_GT,
  T_EQ,
  T_NE,
  T_LE,
  T_GE,
  T_AND,
  T_OR,
  T_NOT,
  T_LBRACE,
  T_RBRACE,
  T_COMMA
};

struct Token {
  int kind;
  int value;
  char text[24];
};

struct Lexer {
  const char *src;
  int pos;
  struct Token tok;
};

struct Var {
  char name[24];
  int value;
};

#define MAX_VARS 64

struct Env {
  struct Var vars[MAX_VARS];
  int count;
  int error;
  int steps;
};

struct Parser {
  struct Lexer lex;
  struct Env *env;
  int depth;
};

static void tok_clear(struct Token *t) {
  t->kind = T_EOF;
  t->value = 0;
  t->text[0] = '\0';
}

static void lexer_init(struct Lexer *l, const char *src) {
  l->src = src;
  l->pos = 0;
  tok_clear(&l->tok);
}

static void lexer_next(struct Lexer *l) {
  const char *s = l->src;
  int p = l->pos;
  struct Token *t = &l->tok;
  tok_clear(t);
  while (s[p] == ' ' || s[p] == '\t' || s[p] == '\n' || s[p] == '\r') {
    p++;
  }
  if (s[p] == '\0') {
    l->pos = p;
    t->kind = T_EOF;
  } else if (is_digit(s[p])) {
    int v = 0;
    int n = 0;
    while (is_digit(s[p])) {
      v = v * 10 + (s[p] - '0');
      if (n < 23) {
        t->text[n++] = s[p];
      }
      p++;
    }
    t->text[n] = '\0';
    t->kind = T_NUM;
    t->value = v;
    l->pos = p;
  } else if (is_alpha(s[p])) {
    int n = 0;
    while (is_alnum(s[p])) {
      if (n < 23) {
        t->text[n++] = s[p];
      }
      p++;
    }
    t->text[n] = '\0';
    t->kind = T_ID;
    l->pos = p;
  } else {
    char c = s[p];
    char d = s[p + 1];
    int step = 1;
    t->value = 0;
    if (c == '+' && d == '=') {
      t->kind = 100;
      step = 2;
    } else if (c == '-' && d == '=') {
      t->kind = 101;
      step = 2;
    } else if (c == '*' && d == '=') {
      t->kind = 102;
      step = 2;
    } else if (c == '/' && d == '=') {
      t->kind = 103;
      step = 2;
    } else if (c == '=' && d == '=') {
      t->kind = T_EQ;
      step = 2;
    } else if (c == '!' && d == '=') {
      t->kind = T_NE;
      step = 2;
    } else if (c == '<' && d == '=') {
      t->kind = T_LE;
      step = 2;
    } else if (c == '>' && d == '=') {
      t->kind = T_GE;
      step = 2;
    } else if (c == '&' && d == '&') {
      t->kind = T_AND;
      step = 2;
    } else if (c == '|' && d == '|') {
      t->kind = T_OR;
      step = 2;
    } else {
      switch (c) {
        case '+': t->kind = T_PLUS; break;
        case '-': t->kind = T_MINUS; break;
        case '*': t->kind = T_STAR; break;
        case '/': t->kind = T_SLASH; break;
        case '%': t->kind = T_PERCENT; break;
        case '(': t->kind = T_LP; break;
        case ')': t->kind = T_RP; break;
        case '=': t->kind = T_ASSIGN; break;
        case ';': t->kind = T_SEMI; break;
        case '<': t->kind = T_LT; break;
        case '>': t->kind = T_GT; break;
        case '!': t->kind = T_NOT; break;
        case '{': t->kind = T_LBRACE; break;
        case '}': t->kind = T_RBRACE; break;
        case ',': t->kind = T_COMMA; break;
        default: t->kind = 999; break;
      }
    }
    l->pos = p + step;
  }
}

static int env_find(struct Env *env, const char *name) {
  int i;
  for (i = 0; i < env->count; i++) {
    if (scmp(env->vars[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

static int env_get(struct Env *env, const char *name) {
  int i = env_find(env, name);
  if (i < 0) {
    env->error = 1;
    return 0;
  }
  return env->vars[i].value;
}

static void env_set(struct Env *env, const char *name, int value) {
  int i = env_find(env, name);
  if (i < 0) {
    if (env->count >= MAX_VARS) {
      env->error = 2;
      i = 0;
    } else {
      i = env->count++;
      {
        int k = 0;
        while (name[k] != '\0' && k < 23) {
          env->vars[i].name[k] = name[k];
          k++;
        }
        env->vars[i].name[k] = '\0';
      }
    }
  }
  if (env->count > 0) {
    env->vars[i].value = value;
  }
}

static void parse_expr(struct Parser *p);
static int parse_unary(struct Parser *p);

static void parser_error(struct Parser *p, int code) {
  if (p->env->error == 0) {
    p->env->error = code;
  }
}

static int parse_primary(struct Parser *p) {
  struct Token *t = &p->lex.tok;
  int v = 0;
  if (t->kind == T_NUM) {
    v = t->value;
    lexer_next(&p->lex);
    return v;
  }
  if (t->kind == T_ID) {
    char name[24];
    int k = 0;
    while (t->text[k] != '\0' && k < 23) {
      name[k] = t->text[k];
      k++;
    }
    name[k] = '\0';
    lexer_next(&p->lex);
    if (p->lex.tok.kind == T_LP) {
      int a = 0;
      int b = 0;
      lexer_next(&p->lex);
      if (p->lex.tok.kind != T_RP) {
        a = 0;
        parse_expr(p);
        a = p->env->vars[0].value;
      }
      lexer_next(&p->lex);
      return a + b;
    }
    return env_get(p->env, name);
  }
  if (t->kind == T_LP) {
    lexer_next(&p->lex);
    v = 0;
    parse_expr(p);
    if (p->lex.tok.kind != T_RP) {
      parser_error(p, 10);
    } else {
      lexer_next(&p->lex);
    }
    return v;
  }
  if (t->kind == T_MINUS) {
    lexer_next(&p->lex);
    return -parse_unary(p);
  }
  if (t->kind == T_PLUS) {
    lexer_next(&p->lex);
    return parse_unary(p);
  }
  if (t->kind == T_NOT) {
    lexer_next(&p->lex);
    return parse_unary(p) == 0;
  }
  parser_error(p, 11);
  return 0;
}

static int parse_unary(struct Parser *p) {
  return parse_primary(p);
}

static int parse_mul(struct Parser *p) {
  int v = parse_unary(p);
  while (p->lex.tok.kind == T_STAR || p->lex.tok.kind == T_SLASH || p->lex.tok.kind == T_PERCENT) {
    int k = p->lex.tok.kind;
    int r;
    lexer_next(&p->lex);
    r = parse_unary(p);
    if (k == T_STAR) {
      v = v * r;
    } else if (k == T_SLASH) {
      if (r == 0) {
        parser_error(p, 12);
        v = 0;
      } else {
        v = v / r;
      }
    } else {
      if (r == 0) {
        parser_error(p, 13);
        v = 0;
      } else {
        v = v % r;
      }
    }
  }
  return v;
}

static int parse_add(struct Parser *p) {
  int v = parse_mul(p);
  while (p->lex.tok.kind == T_PLUS || p->lex.tok.kind == T_MINUS) {
    int k = p->lex.tok.kind;
    int r;
    lexer_next(&p->lex);
    r = parse_mul(p);
    if (k == T_PLUS) {
      v = v + r;
    } else {
      v = v - r;
    }
  }
  return v;
}

static int parse_rel(struct Parser *p) {
  int v = parse_add(p);
  while (p->lex.tok.kind == T_LT || p->lex.tok.kind == T_GT || p->lex.tok.kind == T_LE || p->lex.tok.kind == T_GE) {
    int k = p->lex.tok.kind;
    int r;
    lexer_next(&p->lex);
    r = parse_add(p);
    if (k == T_LT) {
      v = v < r;
    } else if (k == T_GT) {
      v = v > r;
    } else if (k == T_LE) {
      v = v <= r;
    } else {
      v = v >= r;
    }
  }
  return v;
}

static int parse_eq(struct Parser *p) {
  int v = parse_rel(p);
  while (p->lex.tok.kind == T_EQ || p->lex.tok.kind == T_NE) {
    int k = p->lex.tok.kind;
    int r;
    lexer_next(&p->lex);
    r = parse_rel(p);
    if (k == T_EQ) {
      v = v == r;
    } else {
      v = v != r;
    }
  }
  return v;
}

static int parse_and(struct Parser *p) {
  int v = parse_eq(p);
  while (p->lex.tok.kind == T_AND) {
    int r;
    lexer_next(&p->lex);
    r = parse_eq(p);
    v = (v != 0) && (r != 0);
  }
  return v;
}

static int parse_or(struct Parser *p) {
  int v = parse_and(p);
  while (p->lex.tok.kind == T_OR) {
    int r;
    lexer_next(&p->lex);
    r = parse_and(p);
    v = (v != 0) || (r != 0);
  }
  return v;
}

static int current_value;

static void parse_expr(struct Parser *p) {
  struct Token *t = &p->lex.tok;
  if (t->kind == T_ID) {
    char name[24];
    int k = 0;
    while (t->text[k] != '\0' && k < 23) {
      name[k] = t->text[k];
      k++;
    }
    name[k] = '\0';
    {
      struct Lexer saved = p->lex;
      lexer_next(&p->lex);
      if (p->lex.tok.kind == T_ASSIGN || p->lex.tok.kind == 100 || p->lex.tok.kind == 101 || p->lex.tok.kind == 102 || p->lex.tok.kind == 103) {
        int op = p->lex.tok.kind;
        int rhs;
        lexer_next(&p->lex);
        parse_expr(p);
        rhs = current_value;
        if (op == 100) {
          rhs = env_get(p->env, name) + rhs;
        } else if (op == 101) {
          rhs = env_get(p->env, name) - rhs;
        } else if (op == 102) {
          rhs = env_get(p->env, name) * rhs;
        } else if (op == 103) {
          int d = env_get(p->env, name);
          rhs = rhs == 0 ? 0 : d / rhs;
        }
        env_set(p->env, name, rhs);
        current_value = rhs;
      } else {
        p->lex = saved;
        current_value = parse_or(p);
      }
    }
  } else {
    current_value = parse_or(p);
  }
}

static int run_script(const char *src, char *out, int *steps_out) {
  struct Env env;
  struct Parser p;
  int steps = 0;
  int out_n = 0;
  env.count = 0;
  env.error = 0;
  env.steps = 0;
  lexer_init(&p.lex, src);
  p.env = &env;
  p.depth = 0;
  lexer_next(&p.lex);
  while (p.lex.tok.kind != T_EOF && env.error == 0) {
    steps++;
    if (p.lex.tok.kind == T_SEMI) {
      lexer_next(&p.lex);
    } else if (p.lex.tok.kind == T_ID && scmp(p.lex.tok.text, "print") == 0) {
      lexer_next(&p.lex);
      parse_expr(&p);
      if (out_n < 255) {
        out[out_n++] = (char)('0' + ((current_value % 10 + 10) % 10));
      }
    } else {
      parse_expr(&p);
      if (p.lex.tok.kind == T_SEMI) {
        lexer_next(&p.lex);
      } else if (p.lex.tok.kind != T_EOF) {
        env.error = 20;
      }
    }
    if (steps > 5000) {
      env.error = 30;
      break;
    }
  }
  out[out_n] = '\0';
  *steps_out = steps;
  return env.error;
}

static int run_program_tests(void) {
  int total = 0;
  char out[256];
  int steps = 0;
  int rc;
  rc = run_script("a = 5; b = 7; print a * b + 3; print (a + b) * 2 - 4;", out, &steps);
  printf("t1 rc=%d out=%s steps=%d\n", rc, out, steps);
  total += rc * 100 + (int)slen(out) * 10 + steps;
  rc = run_script("x = 1; print x + 2 * 3; y = x == 1 && 4 > 2; print y;", out, &steps);
  printf("t2 rc=%d out=%s steps=%d\n", rc, out, steps);
  total += rc * 100 + (int)slen(out) * 10 + steps;
  rc = run_script("a = 10; a += 5; a -= 3; a *= 2; a /= 4; print a; print a % 3;", out, &steps);
  printf("t3 rc=%d out=%s steps=%d\n", rc, out, steps);
  total += rc * 100 + (int)slen(out) * 10 + steps;
  rc = run_script("z = (1 + 2) * (3 + 4) * (5 + 6); print z % 10; print -5 + 8; print !0 + !1;", out, &steps);
  printf("t4 rc=%d out=%s steps=%d\n", rc, out, steps);
  total += rc * 100 + (int)slen(out) * 10 + steps;
  rc = run_script("bad = 1 / 0; print bad;", out, &steps);
  printf("t5 rc=%d out=%s steps=%d\n", rc, out, steps);
  total += rc * 100 + (int)slen(out) * 10 + steps;
  rc = run_script("print missing + 1;", out, &steps);
  printf("t6 rc=%d out=%s steps=%d\n", rc, out, steps);
  total += rc * 100 + (int)slen(out) * 10 + steps;
  rc = run_script("q = 2; q = q * q; q = q * q; q = q * q; print q % 97;", out, &steps);
  printf("t7 rc=%d out=%s steps=%d\n", rc, out, steps);
  total += rc * 100 + (int)slen(out) * 10 + steps;
  return total;
}

int main(void) {
  int r = run_program_tests();
  printf("total=%d\n", r);
  return r & 255;
}
