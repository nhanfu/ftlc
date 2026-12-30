#include <stdio.h>
#include <string.h>
#include "common.h"

char var_names[MAX_VARS][MAX_NAME];
int var_vals[MAX_VARS];
int n_vars = 0;
struct EvalState estate;
static int scope_base = 0;
static int max_depth = 128;

static int find_var(const char *name) {
  int i;
  for (i = n_vars - 1; i >= 0; i--) {
    if (strcmp(var_names[i], name) == 0) return i;
  }
  return -1;
}

static int add_or_set_var(const char *name, int value) {
  int i;
  for (i = scope_base; i < n_vars; i++) {
    if (strcmp(var_names[i], name) == 0) {
      var_vals[i] = value;
      return 1;
    }
  }
  if (n_vars >= MAX_VARS) {
    estate.aborted = 1;
    return 0;
  }
  int n = 0;
  while (name[n] && n < MAX_NAME - 1) {
    var_names[n_vars][n] = name[n];
    n++;
  }
  var_names[n_vars][n] = 0;
  var_vals[n_vars] = value;
  n_vars++;
  return 1;
}

static int set_var_any(const char *name, int value) {
  int i = find_var(name);
  if (i < 0) {
    estate.aborted = 1;
    return 0;
  }
  var_vals[i] = value;
  return 1;
}

static int tick(void) {
  estate.steps++;
  if (estate.steps > estate.budget) {
    estate.aborted = 1;
    return 0;
  }
  return 1;
}

static int apply_bin(int op, int x, int y) {
  if (op == OP_ADD) return x + y;
  if (op == OP_SUB) return x - y;
  if (op == OP_MUL) return x * y;
  if (op == OP_DIV) {
    if (y == 0) {
      estate.aborted = 1;
      return 0;
    }
    return x / y;
  }
  if (op == OP_MOD) {
    if (y == 0) {
      estate.aborted = 1;
      return 0;
    }
    return x % y;
  }
  if (op == OP_EQ) return x == y;
  if (op == OP_NE) return x != y;
  if (op == OP_LT) return x < y;
  if (op == OP_LE) return x <= y;
  if (op == OP_GT) return x > y;
  if (op == OP_GE) return x >= y;
  if (op == OP_AND) return (x != 0) && (y != 0);
  if (op == OP_OR) return (x != 0) || (y != 0);
  return 0;
}

static int eval_list_print(int head) {
  int cur = head;
  int first = 1;
  while (cur) {
    if (!first) printf(" ");
    first = 0;
    int e = nodes[cur].a;
    if (nodes[e].kind == ND_STR) {
      printf("%s", strings[nodes[e].str_id]);
    } else {
      int v = eval_node(e);
      if (estate.aborted) return 0;
      printf("%d", v);
    }
    cur = nodes[cur].next;
  }
  printf("\n");
  return 0;
}

static int eval_block(int idx);

static int eval_call(int idx) {
  int fidx = find_func(nodes[idx].name);
  if (fidx < 0) {
    estate.aborted = 1;
    return 0;
  }
  int args[MAX_PARAMS];
  int argc = 0;
  int cur = nodes[idx].a;
  while (cur) {
    if (argc >= MAX_PARAMS) {
      estate.aborted = 1;
      return 0;
    }
    args[argc] = eval_node(nodes[cur].a);
    if (estate.aborted) return 0;
    argc++;
    cur = nodes[cur].next;
  }
  if (argc != funcs[fidx].nparams) {
    estate.aborted = 1;
    return 0;
  }
  if (estate.call_depth >= max_depth) {
    estate.aborted = 1;
    return 0;
  }
  int saved_vars = n_vars;
  int saved_base = scope_base;
  scope_base = n_vars;
  int i;
  for (i = 0; i < argc; i++) {
    add_or_set_var(funcs[fidx].params[i], args[i]);
    if (estate.aborted) {
      n_vars = saved_vars;
      scope_base = saved_base;
      return 0;
    }
  }
  estate.call_depth++;
  int saved_ret = estate.ret_flag;
  int saved_ret_val = estate.ret_value;
  estate.ret_flag = 0;
  estate.ret_value = 0;
  int result = eval_block(funcs[fidx].body);
  if (estate.ret_flag) result = estate.ret_value;
  estate.ret_flag = saved_ret;
  estate.ret_value = saved_ret_val;
  estate.call_depth--;
  n_vars = saved_vars;
  scope_base = saved_base;
  return result;
}

static int eval_node(int idx) {
  if (!tick()) return 0;
  if (idx == 0) return 0;
  int kind = nodes[idx].kind;
  if (kind == ND_NUM) return nodes[idx].ival;
  if (kind == ND_STR) return 0;
  if (kind == ND_VAR) {
    int vi = find_var(nodes[idx].name);
    if (vi < 0) {
      estate.aborted = 1;
      return 0;
    }
    return var_vals[vi];
  }
  if (kind == ND_BIN) {
    int op = nodes[idx].op;
    if (op == OP_AND) {
      int l = eval_node(nodes[idx].a);
      if (estate.aborted || !l) return 0;
      return eval_node(nodes[idx].b) != 0;
    }
    if (op == OP_OR) {
      int l = eval_node(nodes[idx].a);
      if (estate.aborted || l) return l != 0;
      return eval_node(nodes[idx].b) != 0;
    }
    int l = eval_node(nodes[idx].a);
    if (estate.aborted) return 0;
    int r = eval_node(nodes[idx].b);
    if (estate.aborted) return 0;
    return apply_bin(op, l, r);
  }
  if (kind == ND_UN) {
    int v = eval_node(nodes[idx].a);
    if (estate.aborted) return 0;
    if (nodes[idx].op == OP_NEG) return -v;
    if (nodes[idx].op == OP_NOT) return v == 0;
    return v;
  }
  if (kind == ND_CALL) return eval_call(idx);
  if (kind == ND_ASSIGN) {
    int v = eval_node(nodes[idx].a);
    if (estate.aborted) return 0;
    set_var_any(nodes[idx].name, v);
    return v;
  }
  if (kind == ND_LET) {
    int v = eval_node(nodes[idx].a);
    if (estate.aborted) return 0;
    add_or_set_var(nodes[idx].name, v);
    return v;
  }
  if (kind == ND_PRINT) return eval_list_print(nodes[idx].a);
  if (kind == ND_IF) {
    int cond = eval_node(nodes[idx].a);
    if (estate.aborted) return 0;
    if (cond) return eval_node(nodes[idx].b);
    if (nodes[idx].c) return eval_node(nodes[idx].c);
    return 0;
  }
  if (kind == ND_WHILE) {
    for (;;) {
      int cond = eval_node(nodes[idx].a);
      if (estate.aborted) return 0;
      if (!cond) break;
      eval_node(nodes[idx].b);
      if (estate.aborted || estate.ret_flag) break;
    }
    return 0;
  }
  if (kind == ND_RETURN) {
    int v = 0;
    if (nodes[idx].a) v = eval_node(nodes[idx].a);
    if (estate.aborted) return 0;
    estate.ret_flag = 1;
    estate.ret_value = v;
    return v;
  }
  if (kind == ND_BLOCK) return eval_block(idx);
  if (kind == ND_EXPR) {
    if (nodes[idx].a) return eval_node(nodes[idx].a);
    return 0;
  }
  if (kind == ND_FUNC) return 0;
  return 0;
}

static int eval_block(int idx) {
  int cur = nodes[idx].a;
  int last = 0;
  while (cur) {
    last = eval_node(cur);
    if (estate.aborted || estate.ret_flag) break;
    cur = nodes[cur].next;
  }
  return last;
}

int eval_program(int root) {
  return eval_block(root);
}

int run_script(const char *src) {
  int ntok = 0;
  int nt = 0;
  const char *p = src;
  while (*p) {
    if (*p == '\n') ntok++;
    p++;
  }
  ntok += 2;
  if (!lex_all(src)) {
    printf("lex error\n");
    return 1;
  }
  nt = n_tokens;
  if (nt <= 0) {
    printf("empty script\n");
    return 1;
  }
  reset_runtime();
  estate.aborted = 0;
  scope_base = 0;
  int root = parse_program();
  if (!parser.ok) {
    printf("parse error: %s\n", parser.error);
    return 1;
  }
  int result = eval_program(root);
  if (estate.aborted) {
    printf("runtime aborted after %d steps\n", estate.steps);
    return 1;
  }
  return result;
}
