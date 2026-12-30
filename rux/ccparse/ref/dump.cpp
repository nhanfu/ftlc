// Reference AST dump for the C parser port: FTLC's own parser (src/front/parse_*.cpp, parser.cpp and the
// rest of src/unity.cpp, unmodified) run on one C file, printing the function bodies as an indented tree.
// The FTLC driver's main is renamed so this file provides main instead. Build it with ref/build.sh.
#define main ftlc_driver_main
#include "unity.cpp"
#undef main

#include <cstdio>
#include <cstring>

using namespace Ftl;

static String dump_read_file(const char* path) {
    String s;
    std::FILE* f = std::fopen(path, "rb");
    if (!f) return s;
    char buf[65536];
    usize n;
    while ((n = std::fread(buf, 1, sizeof buf, f)) > 0) s.append(buf, n);
    std::fclose(f);
    return s;
}

static const char* ekind_name(ExprKind k) {
    static const char* names[] = {
        "Int", "Float", "Str", "Var", "FuncRef", "Neg", "BitNot", "LogNot", "Deref", "AddrOf",
        "Add", "Sub", "Mul", "Div", "Rem", "Shl", "Shr", "BitAnd", "BitOr", "BitXor",
        "Eq", "Ne", "Lt", "Le", "Gt", "Ge", "LogAnd", "LogOr",
        "Assign", "Cond", "Call", "Cast", "Comma", "Member",
        "PreInc", "PostInc", "Syscall", "Sqrt", "Fma", "FRound", "InitList", "Desig", "StmtExpr", "Ovf"};
    return names[int(k)];
}
static const char* skind_name(StmtKind k) {
    static const char* names[] = {
        "Block", "Expr", "Decl", "If", "While", "DoWhile", "For", "Return", "Break", "Continue",
        "Switch", "Case", "Empty", "Try", "Goto", "Label"};
    return names[int(k)];
}
static const char* tkind_name(TypeKind k) {
    static const char* names[] = {
        "void", "bool", "char", "uchar", "short", "ushort", "int", "uint", "long", "ulong", "float", "double",
        "ptr", "array", "func", "struct", "ref", "string", "tparam", "dep"};
    return names[int(k)];
}

static void dump_expr(const Expr* e, int ind);
static void dump_stmt(const Stmt* s, int ind);

static void pad(int ind) {
    for (int i = 0; i < ind; ++i) std::printf("  ");
}

static void dump_expr(const Expr* e, int ind) {
    pad(ind);
    if (!e) { std::printf("null\n"); return; }
    std::printf("%s", ekind_name(e->kind));
    if (e->kind == ExprKind::Int) std::printf(" %lld", (long long)e->ival);
    if (e->kind == ExprKind::Float) std::printf(" %a", e->fval);
    if (e->kind == ExprKind::Var && e->var) std::printf(" %.*s", int(global_interner.name(e->var->name).size()), global_interner.name(e->var->name).data());
    if (e->ty) std::printf(" : %s", tkind_name(e->ty->kind));
    std::printf("\n");
    if (e->kind == ExprKind::Cast) { dump_expr(e->a, ind + 1); return; }
    if (e->kind == ExprKind::StmtExpr) { dump_stmt(e->stmt, ind + 1); return; }
    if (Expr::has_args(e->kind)) {
        for (const Expr* x : e->args()) dump_expr(x, ind + 1);
        return;
    }
    if (e->kind == ExprKind::Cond) {
        dump_expr(e->a, ind + 1);
        dump_expr(e->b, ind + 1);
        dump_expr(e->c, ind + 1);
        return;
    }
    if (e->a) dump_expr(e->a, ind + 1);
    if (e->b) dump_expr(e->b, ind + 1);
}

static void dump_stmt(const Stmt* s, int ind) {
    pad(ind);
    if (!s) { std::printf("null\n"); return; }
    std::printf("%s\n", skind_name(s->kind));
    if (s->expr) dump_expr(s->expr, ind + 1);
    if (s->init) dump_stmt(s->init, ind + 1);
    if (s->body) dump_stmt(s->body, ind + 1);
    // the union after body: else of an If, step of a For, the case value of a Case (printed so the port covers them)
    if (s->kind == StmtKind::If && s->els) { pad(ind + 1); std::printf("Else\n"); dump_stmt(s->els, ind + 2); }
    if (s->kind == StmtKind::For && s->step) { pad(ind + 1); std::printf("Step\n"); dump_expr(s->step, ind + 2); }
    if (s->kind == StmtKind::Case) { pad(ind + 1); std::printf("Value %lld\n", (long long)s->case_value); }
    if (Stmt::has_list(s->kind)) {
        for (const Stmt* x : s->list()) dump_stmt(x, ind + 1);
    }
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    String src = dump_read_file(argv[1]);
    // the same steps as the driver when the library is lexed from source (no library image): the runtime
    // source, then the C prelude sections, then the user file
    init_keywords();
    lex_options.cxx = false;
    LexResult lx;
    set_diag_file("<ftlc runtime>");
    lex(StringView(runtime_source), lx, true);
    lx.runtime_end = lx.tokens.size() - 1;
    set_diag_file("<ftlc prelude>");
    Vec<StringView> headers;
    for (auto [names, text] : prelude_sections())
        if (names.starts_with("-c") && prelude_section_wanted(names, headers, false)) lex(text, lx);
    usize user_start = lx.tokens.size() - 1;
    set_diag_file(argv[1]);
    lex(StringView(src.data(), src.size()), lx, false, nullptr, nullptr);
    Program prog = parse(lx, user_start, false);
    for (Func* f : prog.funcs) {
        if (f->runtime || !f->body) continue;
        StringView nm = global_interner.name(f->name);
        if (nm.starts_with("__ftl_")) continue; // FTLC's own prelude helpers, not the user file
        std::printf("func %.*s\n", int(nm.size()), nm.data());
        dump_stmt(f->body, 1);
    }
    return 0;
}
