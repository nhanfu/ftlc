#ifndef INTERP_COMMON_H
#define INTERP_COMMON_H

#define MAX_TOKENS 2048
#define MAX_NODES 2048
#define MAX_FUNCS 64
#define MAX_PARAMS 8
#define MAX_VARS 256
#define MAX_NAME 32
#define MAX_STR 128
#define MAX_STRINGS 128

enum {
  TOK_EOF = 0,
  TOK_NUM = 1,
  TOK_ID = 2,
  TOK_STR = 3,
  TOK_LET = 4,
  TOK_PRINT = 5,
  TOK_IF = 6,
  TOK_ELSE = 7,
  TOK_WHILE = 8,
  TOK_FUNC = 9,
  TOK_RETURN = 10,
  TOK_EQ = 11,
  TOK_NE = 12,
  TOK_LE = 13,
  TOK_GE = 14,
  TOK_AND = 15,
  TOK_OR = 16,
  TOK_NOT = 17
};

enum {
  ND_NUM = 1,
  ND_STR = 2,
  ND_VAR = 3,
  ND_BIN = 4,
  ND_UN = 5,
  ND_CALL = 6,
  ND_ASSIGN = 7,
  ND_LET = 8,
  ND_PRINT = 9,
  ND_IF = 10,
  ND_WHILE = 11,
  ND_RETURN = 12,
  ND_BLOCK = 13,
  ND_EXPR = 14,
  ND_LIST = 15,
  ND_FUNC = 16
};

enum {
  OP_ADD = 1,
  OP_SUB = 2,
  OP_MUL = 3,
  OP_DIV = 4,
  OP_MOD = 5,
  OP_EQ = 6,
  OP_NE = 7,
  OP_LT = 8,
  OP_LE = 9,
  OP_GT = 10,
  OP_GE = 11,
  OP_AND = 12,
  OP_OR = 13,
  OP_NEG = 14,
  OP_NOT = 15
};

struct Token {
  int kind;
  int num;
  char text[MAX_NAME];
  int str_id;
};

struct Node {
  int kind;
  int op;
  int ival;
  int a;
  int b;
  int c;
  int next;
  int str_id;
  char name[MAX_NAME];
};

struct Func {
  char name[MAX_NAME];
  int nparams;
  char params[MAX_PARAMS][MAX_NAME];
  int body;
};

struct Parser {
  int pos;
  int ntokens;
  int ok;
  int err_count;
  char error[128];
};

struct EvalState {
  int steps;
  int budget;
  int call_depth;
  int ret_flag;
  int ret_value;
  int break_flag;
  int continue_flag;
  int aborted;
};

extern struct Token tokens[MAX_TOKENS];
extern int n_tokens;
extern struct Node nodes[MAX_NODES];
extern int n_nodes;
extern struct Func funcs[MAX_FUNCS];
extern int n_funcs;
extern char strings[MAX_STRINGS][MAX_STR];
extern int n_strings;
extern char var_names[MAX_VARS][MAX_NAME];
extern int var_vals[MAX_VARS];
extern int n_vars;
extern struct Parser parser;
extern struct EvalState estate;

int lex_all(const char *src);
int str_intern(const char *s);
int node_new(int kind);
void node_list_append(int *head, int item);
int parse_program(void);
int find_func(const char *name);
int find_var(const char *name);
int add_var(const char *name, int value);
int eval_node(int idx);
int eval_program(int root);
void reset_runtime(void);
int run_script(const char *src);

#endif
