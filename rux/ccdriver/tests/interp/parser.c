#include <string.h>
#include "common.h"

struct Node nodes[MAX_NODES];
int n_nodes = 1;
struct Func funcs[MAX_FUNCS];
int n_funcs = 0;
struct Parser parser;

static void copy_name(char *dst, const char *src) {
  int i = 0;
  while (src[i] && i < MAX_NAME - 1) {
    dst[i] = src[i];
    i++;
  }
  dst[i] = 0;
}

static void parse_error(const char *msg) {
  if (parser.ok) {
    parser.ok = 0;
    copy_name(parser.error, msg);
  }
}

int node_new(int kind) {
  if (n_nodes >= MAX_NODES) {
    parse_error("too many nodes");
    return 0;
  }
  int idx = n_nodes++;
  nodes[idx].kind = kind;
  nodes[idx].op = 0;
  nodes[idx].ival = 0;
  nodes[idx].a = 0;
  nodes[idx].b = 0;
  nodes[idx].c = 0;
  nodes[idx].next = 0;
  nodes[idx].str_id = 0;
  nodes[idx].name[0] = 0;
  return idx;
}

void node_list_append(int *head, int item) {
  if (item == 0) return;
  if (*head == 0) {
    *head = item;
    return;
  }
  int cur = *head;
  while (nodes[cur].next != 0) cur = nodes[cur].next;
  nodes[cur].next = item;
}

static int cur_kind(void) {
  if (parser.pos >= n_tokens) return TOK_EOF;
  return tokens[parser.pos].kind;
}

static int cur_is(int kind) {
  return cur_kind() == kind;
}

static int advance(void) {
  if (parser.pos < n_tokens) parser.pos++;
  return parser.pos - 1;
}

static int accept(int kind) {
  if (cur_is(kind)) {
    advance();
    return 1;
  }
  return 0;
}

static int expect(int kind, const char *msg) {
  if (accept(kind)) return 1;
  parse_error(msg);
  return 0;
}

static int parse_expr(void);

static int parse_args(int *head) {
  *head = 0;
  if (cur_is(')')) return 1;
  for (;;) {
    int e = parse_expr();
    if (!parser.ok) return 0;
    int item = node_new(ND_LIST);
    if (!item) return 0;
    nodes[item].a = e;
    node_list_append(head, item);
    if (accept(',')) continue;
    break;
  }
  return 1;
}

static int parse_primary(void) {
  if (cur_is(TOK_NUM)) {
    int t = advance();
    int n = node_new(ND_NUM);
    if (!n) return 0;
    nodes[n].ival = tokens[t].num;
    return n;
  }
  if (cur_is(TOK_STR)) {
    int t = advance();
    int n = node_new(ND_STR);
    if (!n) return 0;
    nodes[n].str_id = tokens[t].str_id;
    return n;
  }
  if (cur_is(TOK_ID)) {
    int t = advance();
    if (accept('(')) {
      int n = node_new(ND_CALL);
      if (!n) return 0;
      copy_name(nodes[n].name, tokens[t].text);
      if (!parse_args(&nodes[n].a)) return 0;
      if (!expect(')', "expected ) after arguments")) return 0;
      return n;
    }
    int n = node_new(ND_VAR);
    if (!n) return 0;
    copy_name(nodes[n].name, tokens[t].text);
    return n;
  }
  if (accept('(')) {
    int e = parse_expr();
    if (!parser.ok) return 0;
    if (!expect(')', "expected )")) return 0;
    return e;
  }
  parse_error("expected expression");
  return 0;
}

static int parse_unary(void) {
  if (accept('-')) {
    int e = parse_unary();
    if (!parser.ok) return 0;
    int n = node_new(ND_UN);
    if (!n) return 0;
    nodes[n].op = OP_NEG;
    nodes[n].a = e;
    return n;
  }
  if (accept(TOK_NOT)) {
    int e = parse_unary();
    if (!parser.ok) return 0;
    int n = node_new(ND_UN);
    if (!n) return 0;
    nodes[n].op = OP_NOT;
    nodes[n].a = e;
    return n;
  }
  if (accept('+')) return parse_unary();
  return parse_primary();
}

static int make_bin(int op, int left, int right) {
  int n = node_new(ND_BIN);
  if (!n) return 0;
  nodes[n].op = op;
  nodes[n].a = left;
  nodes[n].b = right;
  return n;
}

static int parse_mul(void) {
  int left = parse_unary();
  if (!parser.ok) return 0;
  while (cur_is('*') || cur_is('/') || cur_is('%')) {
    int op = OP_MUL;
    if (accept('*')) op = OP_MUL;
    else if (accept('/')) op = OP_DIV;
    else if (accept('%')) op = OP_MOD;
    int right = parse_unary();
    if (!parser.ok) return 0;
    left = make_bin(op, left, right);
    if (!left) return 0;
  }
  return left;
}

static int parse_add(void) {
  int left = parse_mul();
  if (!parser.ok) return 0;
  while (cur_is('+') || cur_is('-')) {
    int op = OP_ADD;
    if (accept('+')) op = OP_ADD;
    else if (accept('-')) op = OP_SUB;
    int right = parse_mul();
    if (!parser.ok) return 0;
    left = make_bin(op, left, right);
    if (!left) return 0;
  }
  return left;
}

static int parse_rel(void) {
  int left = parse_add();
  if (!parser.ok) return 0;
  while (cur_is('<') || cur_is('>') || cur_is(TOK_LE) || cur_is(TOK_GE)) {
    int op = OP_LT;
    if (accept('<')) op = OP_LT;
    else if (accept('>')) op = OP_GT;
    else if (accept(TOK_LE)) op = OP_LE;
    else if (accept(TOK_GE)) op = OP_GE;
    int right = parse_add();
    if (!parser.ok) return 0;
    left = make_bin(op, left, right);
    if (!left) return 0;
  }
  return left;
}

static int parse_eq(void) {
  int left = parse_rel();
  if (!parser.ok) return 0;
  while (cur_is(TOK_EQ) || cur_is(TOK_NE)) {
    int op = OP_EQ;
    if (accept(TOK_EQ)) op = OP_EQ;
    else if (accept(TOK_NE)) op = OP_NE;
    int right = parse_rel();
    if (!parser.ok) return 0;
    left = make_bin(op, left, right);
    if (!left) return 0;
  }
  return left;
}

static int parse_and(void) {
  int left = parse_eq();
  if (!parser.ok) return 0;
  while (accept(TOK_AND)) {
    int right = parse_eq();
    if (!parser.ok) return 0;
    left = make_bin(OP_AND, left, right);
    if (!left) return 0;
  }
  return left;
}

static int parse_or(void) {
  int left = parse_and();
  if (!parser.ok) return 0;
  while (accept(TOK_OR)) {
    int right = parse_and();
    if (!parser.ok) return 0;
    left = make_bin(OP_OR, left, right);
    if (!left) return 0;
  }
  return left;
}

static int parse_expr(void) {
  int e = parse_or();
  if (!parser.ok) return 0;
  if (accept('=')) {
    if (nodes[e].kind != ND_VAR) {
      parse_error("assignment target must be a variable");
      return 0;
    }
    int rhs = parse_expr();
    if (!parser.ok) return 0;
    int n = node_new(ND_ASSIGN);
    if (!n) return 0;
    copy_name(nodes[n].name, nodes[e].name);
    nodes[n].a = rhs;
    return n;
  }
  return e;
}

static int parse_stmt(void);

static int parse_block(void) {
  int blk = node_new(ND_BLOCK);
  if (!blk) return 0;
  if (!expect('{', "expected {")) return 0;
  while (parser.ok && !cur_is('}')) {
    if (cur_is(TOK_EOF)) {
      parse_error("unexpected end of input in block");
      return 0;
    }
    int s = parse_stmt();
    if (!parser.ok) return 0;
    node_list_append(&nodes[blk].a, s);
  }
  if (!expect('}', "expected }")) return 0;
  return blk;
}

static int parse_print(void) {
  int n = node_new(ND_PRINT);
  if (!n) return 0;
  for (;;) {
    int e = parse_expr();
    if (!parser.ok) return 0;
    int item = node_new(ND_LIST);
    if (!item) return 0;
    nodes[item].a = e;
    node_list_append(&nodes[n].a, item);
    if (accept(',')) continue;
    break;
  }
  if (!expect(';', "expected ; after print")) return 0;
  return n;
}

static int parse_if(void) {
  int n = node_new(ND_IF);
  if (!n) return 0;
  if (!expect('(', "expected ( after if")) return 0;
  nodes[n].a = parse_expr();
  if (!parser.ok) return 0;
  if (!expect(')', "expected ) after if condition")) return 0;
  nodes[n].b = parse_stmt();
  if (!parser.ok) return 0;
  if (accept(TOK_ELSE)) {
    nodes[n].c = parse_stmt();
    if (!parser.ok) return 0;
  }
  return n;
}

static int parse_while(void) {
  int n = node_new(ND_WHILE);
  if (!n) return 0;
  if (!expect('(', "expected ( after while")) return 0;
  nodes[n].a = parse_expr();
  if (!parser.ok) return 0;
  if (!expect(')', "expected ) after while condition")) return 0;
  nodes[n].b = parse_stmt();
  if (!parser.ok) return 0;
  return n;
}

static int parse_return(void) {
  int n = node_new(ND_RETURN);
  if (!n) return 0;
  if (!cur_is(';')) {
    nodes[n].a = parse_expr();
    if (!parser.ok) return 0;
  }
  if (!expect(';', "expected ; after return")) return 0;
  return n;
}

static int parse_stmt(void) {
  if (cur_is(TOK_LET)) {
    advance();
    if (!cur_is(TOK_ID)) {
      parse_error("expected variable name after let");
      return 0;
    }
    int t = advance();
    if (!expect('=', "expected = in let")) return 0;
    int e = parse_expr();
    if (!parser.ok) return 0;
    if (!expect(';', "expected ; after let")) return 0;
    int n = node_new(ND_LET);
    if (!n) return 0;
    copy_name(nodes[n].name, tokens[t].text);
    nodes[n].a = e;
    return n;
  }
  if (cur_is(TOK_PRINT)) {
    advance();
    return parse_print();
  }
  if (cur_is(TOK_IF)) {
    advance();
    return parse_if();
  }
  if (cur_is(TOK_WHILE)) {
    advance();
    return parse_while();
  }
  if (cur_is(TOK_RETURN)) {
    advance();
    return parse_return();
  }
  if (cur_is('{')) return parse_block();
  if (accept(';')) {
    int n = node_new(ND_EXPR);
    if (!n) return 0;
    nodes[n].a = 0;
    return n;
  }
  int e = parse_expr();
  if (!parser.ok) return 0;
  if (!expect(';', "expected ; after expression")) return 0;
  int n = node_new(ND_EXPR);
  if (!n) return 0;
  nodes[n].a = e;
  return n;
}

static int parse_function(void) {
  if (!expect(TOK_FUNC, "expected func")) return 0;
  if (!cur_is(TOK_ID)) {
    parse_error("expected function name");
    return 0;
  }
  int t = advance();
  if (n_funcs >= MAX_FUNCS) {
    parse_error("too many functions");
    return 0;
  }
  int fidx = n_funcs++;
  copy_name(funcs[fidx].name, tokens[t].text);
  funcs[fidx].nparams = 0;
  funcs[fidx].body = 0;
  if (!expect('(', "expected ( after function name")) return 0;
  if (!cur_is(')')) {
    for (;;) {
      if (!cur_is(TOK_ID)) {
        parse_error("expected parameter name");
        return 0;
      }
      int pt = advance();
      if (funcs[fidx].nparams >= MAX_PARAMS) {
        parse_error("too many parameters");
        return 0;
      }
      copy_name(funcs[fidx].params[funcs[fidx].nparams], tokens[pt].text);
      funcs[fidx].nparams++;
      if (accept(',')) continue;
      break;
    }
  }
  if (!expect(')', "expected ) after parameters")) return 0;
  if (!cur_is('{')) {
    parse_error("expected function body");
    return 0;
  }
  funcs[fidx].body = parse_block();
  if (!parser.ok) return 0;
  int n = node_new(ND_FUNC);
  if (!n) return 0;
  copy_name(nodes[n].name, funcs[fidx].name);
  nodes[n].ival = fidx;
  return n;
}

int parse_program(void) {
  parser.pos = 0;
  parser.ok = 1;
  parser.err_count = 0;
  parser.error[0] = 0;
  n_nodes = 1;
  n_funcs = 0;
  int root = node_new(ND_BLOCK);
  if (!root) return 0;
  while (parser.ok && !cur_is(TOK_EOF)) {
    int item;
    if (cur_is(TOK_FUNC)) item = parse_function();
    else item = parse_stmt();
    if (!parser.ok) break;
    node_list_append(&nodes[root].a, item);
  }
  return root;
}

int find_func(const char *name) {
  int i;
  for (i = 0; i < n_funcs; i++) {
    if (strcmp(funcs[i].name, name) == 0) return i;
  }
  return -1;
}

void reset_runtime(void) {
  n_vars = 0;
  estate.steps = 0;
  estate.budget = 5000000;
  estate.call_depth = 0;
  estate.ret_flag = 0;
  estate.ret_value = 0;
  estate.break_flag = 0;
  estate.continue_flag = 0;
}
